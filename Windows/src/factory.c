#include "factory.h"
#include "draw.h"
#include <winspool.h>
#include <stdlib.h>

enum {
    factory_printerFailure = 20,
    factory_startFailure,
    factory_uncertainPrint,
    factory_receiptFailure,
    factory_uncertainReceipt,
    factory_submissionWithoutReceipt
};

typedef struct {
    HANDLE own_file;
    LARGE_INTEGER fileOffset_byte;
    const char *bor_printStage_byte;
    int spoolerJobIdentifier;
    size_t pageCount_page, labelCount_elem, matrixCodeCount, completedPageCount_page;
    DWORD systemError;
    bool isAborted;
} factory_receipt;

static bool write_byteSequence(HANDLE bor_file, const char *bor_buffer_byte, DWORD length_byte) {
    DWORD writtenLength_byte;
    return WriteFile(bor_file, bor_buffer_byte, length_byte, &writtenLength_byte, NULL) &&
           writtenLength_byte == length_byte;
}

static bool write_escapedName(HANDLE bor_file, const wchar_t *bor_fieldValue_elem) {
    int length_byte =
        WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, bor_fieldValue_elem, -1, NULL, 0, NULL, NULL);
    if (!length_byte)
        return false;
    char *own_encodedName_byte = malloc((size_t)length_byte);
    if (!own_encodedName_byte)
        return false;
    bool isSuccessful = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, bor_fieldValue_elem, -1,
                                            own_encodedName_byte, length_byte, NULL, NULL) == length_byte;
    int startOffset_byte = 0;
    for (int readOffset_byte = 0; isSuccessful && readOffset_byte < length_byte - 1; readOffset_byte++) {
        unsigned char character_byte = (unsigned char)own_encodedName_byte[readOffset_byte];
        if (character_byte < 32 || character_byte == '"' || character_byte == '\\') {
            char own_escapeSequence_byte[7];
            snprintf(own_escapeSequence_byte, sizeof(own_escapeSequence_byte), "\\u%04x",
                     (unsigned)character_byte);
            isSuccessful = write_byteSequence(bor_file, own_encodedName_byte + startOffset_byte,
                                              (DWORD)(readOffset_byte - startOffset_byte)) &&
                           write_byteSequence(bor_file, own_escapeSequence_byte, 6);
            startOffset_byte = readOffset_byte + 1;
        }
    }
    isSuccessful = isSuccessful && write_byteSequence(bor_file, own_encodedName_byte + startOffset_byte,
                                                      (DWORD)(length_byte - 1 - startOffset_byte));
    free(own_encodedName_byte);
    return isSuccessful;
}

/* The exclusive file and the immutable name prefix survive a lost process. */
static bool initialize_receipt(factory_receipt *bor_receipt, const wchar_t *bor_printerName_elem,
                               const wchar_t *bor_orderNumber_elem) {
    static const char orderPrefix_byte[] = "{\"order\":\"", printerPrefix_byte[] = "\",\"printer\":\"",
                      fieldSeparator_byte[] = "\",";
    return GetFileType(bor_receipt->own_file) == FILE_TYPE_DISK &&
           write_byteSequence(bor_receipt->own_file, orderPrefix_byte, sizeof(orderPrefix_byte) - 1) &&
           write_escapedName(bor_receipt->own_file, bor_orderNumber_elem) &&
           write_byteSequence(bor_receipt->own_file, printerPrefix_byte, sizeof(printerPrefix_byte) - 1) &&
           write_escapedName(bor_receipt->own_file, bor_printerName_elem) &&
           write_byteSequence(bor_receipt->own_file, fieldSeparator_byte, sizeof(fieldSeparator_byte) - 1) &&
           SetFilePointerEx(bor_receipt->own_file, (LARGE_INTEGER){0}, &bor_receipt->fileOffset_byte,
                            FILE_CURRENT);
}

static bool write_receiptCheckpoint(const factory_receipt *bor_receipt, int printStatus) {
    char own_receiptSuffix_byte[320];
    const char *bor_submissionState_byte =
        printStatus == 0                                                               ? "true"
        : bor_receipt->spoolerJobIdentifier || printStatus == factory_uncertainReceipt ? "null"
                                                                                       : "false";
    int length_byte =
        snprintf(own_receiptSuffix_byte, sizeof(own_receiptSuffix_byte),
                 "\"status\":%d,\"stage\":\"%s\",\"submitted\":%s,\"jobId\":%d,"
                 "\"pages\":%zu,\"labels\":%zu,\"qrCodes\":%zu,\"pagesCompleted\":%zu,"
                 "\"win32Error\":%lu,\"aborted\":%s}\n",
                 printStatus, bor_receipt->bor_printStage_byte, bor_submissionState_byte,
                 bor_receipt->spoolerJobIdentifier, bor_receipt->pageCount_page, bor_receipt->labelCount_elem,
                 bor_receipt->matrixCodeCount, bor_receipt->completedPageCount_page, bor_receipt->systemError,
                 bor_receipt->isAborted ? "true" : "false");
    return length_byte > 0 && (size_t)length_byte < sizeof(own_receiptSuffix_byte) &&
           SetFilePointerEx(bor_receipt->own_file, bor_receipt->fileOffset_byte, NULL, FILE_BEGIN) &&
           write_byteSequence(bor_receipt->own_file, own_receiptSuffix_byte, (DWORD)length_byte) &&
           SetEndOfFile(bor_receipt->own_file) && FlushFileBuffers(bor_receipt->own_file);
}

static void set_printStage(factory_receipt *bor_receipt, const char *bor_stageName_byte) {
    bor_receipt->bor_printStage_byte = bor_stageName_byte;
    SetLastError(ERROR_SUCCESS);
}

/* Merge this job's sheet settings with the driver's private DEVMODE. */
static HDC create_printerContext_give(factory_receipt *bor_receipt, wchar_t *bor_printerName_elem) {
    HANDLE own_printerHandle;
    set_printStage(bor_receipt, "openPrinter");
    if (!OpenPrinterW(bor_printerName_elem, &own_printerHandle, NULL)) {
        bor_receipt->systemError = GetLastError();
        return NULL;
    }
    set_printStage(bor_receipt, "documentProperties");
    LONG byteCount_byte = DocumentPropertiesW(NULL, own_printerHandle, bor_printerName_elem, NULL, NULL, 0);
    DEVMODEW *own_printerConfiguration =
        byteCount_byte > 0 ? calloc(1, max((size_t)byteCount_byte, sizeof(*own_printerConfiguration))) : NULL;
    HDC own_deviceContext = NULL;
    if (own_printerConfiguration &&
        DocumentPropertiesW(NULL, own_printerHandle, bor_printerName_elem, own_printerConfiguration, NULL,
                            DM_OUT_BUFFER) == IDOK) {
        own_printerConfiguration->dmFields = DM_ORIENTATION | DM_PAPERSIZE | DM_COPIES | DM_SCALE | DM_DUPLEX;
        own_printerConfiguration->dmOrientation = DMORIENT_PORTRAIT;
        own_printerConfiguration->dmPaperSize = DMPAPER_A4;
        own_printerConfiguration->dmCopies = 1;
        own_printerConfiguration->dmScale = 100;
        own_printerConfiguration->dmDuplex = DMDUP_SIMPLEX;
        if (DocumentPropertiesW(NULL, own_printerHandle, bor_printerName_elem, own_printerConfiguration,
                                own_printerConfiguration, DM_IN_BUFFER | DM_OUT_BUFFER) == IDOK) {
            set_printStage(bor_receipt, "createDC");
            own_deviceContext = CreateDCW(NULL, bor_printerName_elem, NULL, own_printerConfiguration);
        }
    }
    if (!own_deviceContext)
        bor_receipt->systemError =
            byteCount_byte > 0 && !own_printerConfiguration ? ERROR_NOT_ENOUGH_MEMORY : GetLastError();
    free(own_printerConfiguration);
    ClosePrinter(own_printerHandle);
    return own_deviceContext;
}

static int submit_printJob(factory_receipt *bor_receipt, HDC bor_deviceContext,
                           const wchar_t *bor_orderNumber_elem, const job_printJob *bor_job) {
    DOCINFOW documentInformation = {.cbSize = sizeof(documentInformation),
                                    .lpszDocName = bor_orderNumber_elem};
    set_printStage(bor_receipt, "startDoc");
    int printJobIdentifier = StartDocW(bor_deviceContext, &documentInformation);
    if (printJobIdentifier <= 0) {
        bor_receipt->systemError = GetLastError();
        return factory_startFailure;
    }
    bor_receipt->spoolerJobIdentifier = printJobIdentifier;
    set_printStage(bor_receipt, "report");
    int printStatus = factory_uncertainReceipt;
    if (!write_receiptCheckpoint(bor_receipt, printStatus))
        goto printFailure;
    printStatus = factory_uncertainPrint;
    for (; bor_receipt->completedPageCount_page < bor_receipt->pageCount_page;
         bor_receipt->completedPageCount_page++) {
        set_printStage(bor_receipt, "startPage");
        if (StartPage(bor_deviceContext) <= 0)
            goto printFailure;
        set_printStage(bor_receipt, "draw");
        if (!graphics_render_stickerSheet(bor_deviceContext, bor_job, bor_receipt->completedPageCount_page))
            goto printFailure;
        set_printStage(bor_receipt, "endPage");
        if (EndPage(bor_deviceContext) <= 0)
            goto printFailure;
    }
    set_printStage(bor_receipt, "endDoc");
    if (EndDoc(bor_deviceContext) > 0) {
        bor_receipt->bor_printStage_byte = "submitted";
        return 0;
    }
printFailure:
    bor_receipt->systemError = GetLastError();
    bor_receipt->isAborted = AbortDoc(bor_deviceContext) > 0;
    return printStatus;
}

int factory_process_printJob(const wchar_t *bor_printerName_elem, const wchar_t *bor_orderNumber_elem,
                             const wchar_t *bor_receiptPath_elem, const job_printJob *bor_job,
                             int printStatus) {
    if (!bor_receiptPath_elem || !*bor_receiptPath_elem)
        return 2;
    if (!bor_printerName_elem)
        bor_printerName_elem = L"";
    if (!bor_orderNumber_elem)
        bor_orderNumber_elem = L"";
    if (!printStatus && (!*bor_printerName_elem || !*bor_orderNumber_elem || !bor_job))
        printStatus = 2;
    factory_receipt receipt = {.bor_printStage_byte = "input"};
    receipt.own_file =
        CreateFileW(bor_receiptPath_elem, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (receipt.own_file == INVALID_HANDLE_VALUE)
        return factory_receiptFailure;
    bool isSuccessful = initialize_receipt(&receipt, bor_printerName_elem, bor_orderNumber_elem);
    if (isSuccessful && !printStatus) {
        receipt.pageCount_page = graphics_calculate_pageCount_page(bor_job);
        receipt.labelCount_elem = job_calculate_stickerCount_elem(bor_job);
        receipt.matrixCodeCount = job_calculate_matrixCodeCount_elem(bor_job);
        receipt.bor_printStage_byte = "pending";
        isSuccessful = write_receiptCheckpoint(&receipt, factory_uncertainReceipt);
        if (isSuccessful) {
            HDC own_deviceContext = create_printerContext_give(&receipt, (wchar_t *)bor_printerName_elem);
            printStatus = own_deviceContext
                              ? submit_printJob(&receipt, own_deviceContext, bor_orderNumber_elem, bor_job)
                              : factory_printerFailure;
            if (own_deviceContext)
                DeleteDC(own_deviceContext);
        }
    }
    isSuccessful = isSuccessful && write_receiptCheckpoint(&receipt, printStatus);
    if (!CloseHandle(receipt.own_file) || !isSuccessful) {
        if (!receipt.spoolerJobIdentifier)
            return factory_receiptFailure;
        return printStatus ? factory_uncertainReceipt : factory_submissionWithoutReceipt;
    }
    return printStatus;
}
