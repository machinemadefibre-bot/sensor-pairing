#include "factory.h"
#include "draw.h"
#include <winspool.h>
#include <stdlib.h>

enum {
    file_factory_call_x_int_val_cnst_printerFailure_x = 20,
    file_factory_call_x_int_val_cnst_startFailure_x,
    file_factory_call_x_int_val_cnst_uncertainPrint_x,
    file_factory_call_x_int_val_cnst_receiptFailure_x,
    file_factory_call_x_int_val_cnst_uncertainReceipt_x,
    file_factory_call_x_int_val_cnst_submissionWithoutReceipt_x
};

typedef struct {
    HANDLE fld_factory_call_own_handle_val_hdl_file_x;
    LARGE_INTEGER fld_factory_call_x_largeInteger_val_off_fileOffset_byte;
    const char *stage;
    int fld_factory_call_x_int_val_receipt_spoolerJobIdentifier_x;
    size_t pages,labels,fld_factory_call_x_size_val_cnt_matrixCodeCount_elem,fld_factory_call_x_size_val_cnt_completedPageCount_page;
    DWORD fld_factory_call_x_dword_val_receipt_systemError_x;
    bool aborted;
} file_factory_call_x_recReceipt_val_als_receipt_x;

static bool int_factory_call_write_byteSequence_x_x_bool_x(HANDLE prm_factory_call_bor_handle_val_hdl_file_x,
    const char *prm_factory_call_bor_char_ptrC_in_buffer_byte,
    DWORD prm_factory_call_x_dword_val_len_length_byte) {
    DWORD loc_factory_call_x_dword_val_len_writtenLength_byte;
    return WriteFile(prm_factory_call_bor_handle_val_hdl_file_x,
               prm_factory_call_bor_char_ptrC_in_buffer_byte,
               prm_factory_call_x_dword_val_len_length_byte,
               &loc_factory_call_x_dword_val_len_writtenLength_byte,
               NULL) &&
           loc_factory_call_x_dword_val_len_writtenLength_byte == prm_factory_call_x_dword_val_len_length_byte;
}

static bool int_factory_call_write_escapedName_x_x_bool_x(
    HANDLE prm_factory_call_bor_handle_val_hdl_file_x, const wchar_t *prm_factory_call_bor_wChr_ptrC_in_fieldValue_elem) {
    int loc_factory_call_x_int_val_len_length_byte =
        WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, prm_factory_call_bor_wChr_ptrC_in_fieldValue_elem, -1, NULL, 0, NULL, NULL);
    if(!loc_factory_call_x_int_val_len_length_byte)return false;
    char *loc_factory_call_own_char_ptr_res_encodedName_byte=malloc((size_t)loc_factory_call_x_int_val_len_length_byte);
    if(!loc_factory_call_own_char_ptr_res_encodedName_byte)return false;
    bool loc_factory_call_x_bool_val_flag_isSuccessful_x = WideCharToMultiByte(CP_UTF8,
                                                               WC_ERR_INVALID_CHARS,
                                                               prm_factory_call_bor_wChr_ptrC_in_fieldValue_elem,
                                                               -1,
                                                               loc_factory_call_own_char_ptr_res_encodedName_byte,
                                                               loc_factory_call_x_int_val_len_length_byte,
                                                               NULL,
                                                               NULL) == loc_factory_call_x_int_val_len_length_byte;
    int loc_factory_call_x_int_val_off_startOffset_byte=0;
    for(int loc_factory_call_x_int_val_off_readOffset_byte = 0;
        loc_factory_call_x_bool_val_flag_isSuccessful_x &&
        loc_factory_call_x_int_val_off_readOffset_byte < loc_factory_call_x_int_val_len_length_byte - 1;
        loc_factory_call_x_int_val_off_readOffset_byte++) {
        unsigned char loc_factory_call_x_uChr_val_res_character_byte =
            (unsigned char)loc_factory_call_own_char_ptr_res_encodedName_byte[loc_factory_call_x_int_val_off_readOffset_byte];
        if(loc_factory_call_x_uChr_val_res_character_byte < 32 || loc_factory_call_x_uChr_val_res_character_byte == '"' ||
            loc_factory_call_x_uChr_val_res_character_byte == '\\') {
            char loc_factory_call_own_char_arr7_buffer_escapeSequence_byte[7];
            snprintf(loc_factory_call_own_char_arr7_buffer_escapeSequence_byte,
                sizeof(loc_factory_call_own_char_arr7_buffer_escapeSequence_byte),
                "\\u%04x",
                (unsigned)loc_factory_call_x_uChr_val_res_character_byte);
            loc_factory_call_x_bool_val_flag_isSuccessful_x =
                int_factory_call_write_byteSequence_x_x_bool_x(prm_factory_call_bor_handle_val_hdl_file_x,
                    loc_factory_call_own_char_ptr_res_encodedName_byte + loc_factory_call_x_int_val_off_startOffset_byte,
                    (DWORD)(loc_factory_call_x_int_val_off_readOffset_byte - loc_factory_call_x_int_val_off_startOffset_byte)) &&
                int_factory_call_write_byteSequence_x_x_bool_x(
                    prm_factory_call_bor_handle_val_hdl_file_x, loc_factory_call_own_char_arr7_buffer_escapeSequence_byte, 6);
            loc_factory_call_x_int_val_off_startOffset_byte=loc_factory_call_x_int_val_off_readOffset_byte+1;
        }
    }
    loc_factory_call_x_bool_val_flag_isSuccessful_x =
        loc_factory_call_x_bool_val_flag_isSuccessful_x &&
        int_factory_call_write_byteSequence_x_x_bool_x(prm_factory_call_bor_handle_val_hdl_file_x,
            loc_factory_call_own_char_ptr_res_encodedName_byte + loc_factory_call_x_int_val_off_startOffset_byte,
            (DWORD)(loc_factory_call_x_int_val_len_length_byte - 1 - loc_factory_call_x_int_val_off_startOffset_byte));
    free(loc_factory_call_own_char_ptr_res_encodedName_byte);
    return loc_factory_call_x_bool_val_flag_isSuccessful_x;
}

/* The exclusive file and the immutable name prefix survive a lost process. */
static bool int_factory_call_initialize_receipt_x_x_bool_x(
    file_factory_call_x_recReceipt_val_als_receipt_x *prm_factory_call_bor_receipt_ptr_io_receipt_x,
    const wchar_t *printer,
    const wchar_t *order) {
    static const char loc_factory_call_x_char_arr11C_buffer_orderPrefix_byte[] = "{\"order\":\"",
                      loc_factory_call_x_char_arr14C_buffer_printerPrefix_byte[] = "\",\"printer\":\"",
                      loc_factory_call_x_char_arr3C_buffer_fieldSeparator_byte[] = "\",";
    return GetFileType(prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x) == FILE_TYPE_DISK &&
           int_factory_call_write_byteSequence_x_x_bool_x(
               prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x,
               loc_factory_call_x_char_arr11C_buffer_orderPrefix_byte,
               sizeof(loc_factory_call_x_char_arr11C_buffer_orderPrefix_byte) - 1) &&
           int_factory_call_write_escapedName_x_x_bool_x(
               prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x, order) &&
           int_factory_call_write_byteSequence_x_x_bool_x(
               prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x,
               loc_factory_call_x_char_arr14C_buffer_printerPrefix_byte,
               sizeof(loc_factory_call_x_char_arr14C_buffer_printerPrefix_byte) - 1) &&
           int_factory_call_write_escapedName_x_x_bool_x(
               prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x, printer) &&
           int_factory_call_write_byteSequence_x_x_bool_x(
               prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x,
               loc_factory_call_x_char_arr3C_buffer_fieldSeparator_byte,
               sizeof(loc_factory_call_x_char_arr3C_buffer_fieldSeparator_byte) - 1) &&
           SetFilePointerEx(prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_own_handle_val_hdl_file_x,
               (LARGE_INTEGER){0},
               &prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_largeInteger_val_off_fileOffset_byte,
               FILE_CURRENT);
}

static bool int_factory_call_write_receiptCheckpoint_x_x_bool_x(
    const file_factory_call_x_recReceipt_val_als_receipt_x *prm_factory_call_bor_receipt_ptrC_in_receipt_x, int status) {
    char loc_factory_call_own_char_arr320_buffer_receiptSuffix_byte[320];
    const char *submitted =
        status == 0 ? "true"
        : prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_x_int_val_receipt_spoolerJobIdentifier_x ||
                status == file_factory_call_x_int_val_cnst_uncertainReceipt_x
            ? "null"
            : "false";
    int loc_factory_call_x_int_val_len_length_byte = snprintf(loc_factory_call_own_char_arr320_buffer_receiptSuffix_byte,
        sizeof(loc_factory_call_own_char_arr320_buffer_receiptSuffix_byte),
        "\"status\":%d,\"stage\":\"%s\",\"submitted\":%s,\"jobId\":%d,"
        "\"pages\":%zu,\"labels\":%zu,\"qrCodes\":%zu,\"pagesCompleted\":%zu,"
        "\"win32Error\":%lu,\"aborted\":%s}\n",
        status,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->stage,
        submitted,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_x_int_val_receipt_spoolerJobIdentifier_x,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->pages,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->labels,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_x_size_val_cnt_matrixCodeCount_elem,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_x_size_val_cnt_completedPageCount_page,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_x_dword_val_receipt_systemError_x,
        prm_factory_call_bor_receipt_ptrC_in_receipt_x->aborted ? "true" : "false");
    return loc_factory_call_x_int_val_len_length_byte > 0 &&
           (size_t)loc_factory_call_x_int_val_len_length_byte < sizeof(loc_factory_call_own_char_arr320_buffer_receiptSuffix_byte) &&
           SetFilePointerEx(prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_own_handle_val_hdl_file_x,
               prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_x_largeInteger_val_off_fileOffset_byte,
               NULL,
               FILE_BEGIN) &&
           int_factory_call_write_byteSequence_x_x_bool_x(
               prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_own_handle_val_hdl_file_x,
               loc_factory_call_own_char_arr320_buffer_receiptSuffix_byte,
               (DWORD)loc_factory_call_x_int_val_len_length_byte) &&
           SetEndOfFile(prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_own_handle_val_hdl_file_x) &&
           FlushFileBuffers(prm_factory_call_bor_receipt_ptrC_in_receipt_x->fld_factory_call_own_handle_val_hdl_file_x);
}

static void int_factory_call_set_printStage_x_x_void_x(
    file_factory_call_x_recReceipt_val_als_receipt_x *prm_factory_call_bor_receipt_ptr_io_receipt_x,
    const char *prm_factory_call_bor_char_ptrC_in_stageName_byte) {
    prm_factory_call_bor_receipt_ptr_io_receipt_x->stage=prm_factory_call_bor_char_ptrC_in_stageName_byte;
    SetLastError(ERROR_SUCCESS);
}

/* Merge this job's sheet settings with the driver's private DEVMODE. */
static HDC int_factory_call_create_printerContext_x_give_hdc_x(
    file_factory_call_x_recReceipt_val_als_receipt_x *prm_factory_call_bor_receipt_ptr_io_receipt_x,
    wchar_t *prm_factory_call_bor_wChr_ptr_io_printerName_elem) {
    HANDLE loc_factory_call_own_handle_val_hdl_printerHandle_x;
    int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"openPrinter");
    if(!OpenPrinterW(prm_factory_call_bor_wChr_ptr_io_printerName_elem,&loc_factory_call_own_handle_val_hdl_printerHandle_x,NULL)){
        prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_dword_val_receipt_systemError_x=GetLastError();
        return NULL;
    }
    int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"documentProperties");
    LONG loc_factory_call_x_long_val_cnt_byteCount_byte = DocumentPropertiesW(
        NULL, loc_factory_call_own_handle_val_hdl_printerHandle_x, prm_factory_call_bor_wChr_ptr_io_printerName_elem, NULL, NULL, 0);
    DEVMODEW *loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x =
        loc_factory_call_x_long_val_cnt_byteCount_byte > 0
            ? calloc(1,
                  max((size_t)loc_factory_call_x_long_val_cnt_byteCount_byte,
                      sizeof(*loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x)))
            : NULL;
    HDC loc_factory_call_own_hdc_val_hdl_deviceContext_x=NULL;
    if(loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x && DocumentPropertiesW(NULL,
                                                                           loc_factory_call_own_handle_val_hdl_printerHandle_x,
                                                                           prm_factory_call_bor_wChr_ptr_io_printerName_elem,
                                                                           loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x,
                                                                           NULL,
                                                                           DM_OUT_BUFFER) == IDOK) {
        loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x->dmFields=DM_ORIENTATION|DM_PAPERSIZE|DM_COPIES|DM_SCALE|DM_DUPLEX;
        loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x->dmOrientation=DMORIENT_PORTRAIT;
        loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x->dmPaperSize=DMPAPER_A4;
        loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x->dmCopies=1;
        loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x->dmScale=100;
        loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x->dmDuplex=DMDUP_SIMPLEX;
        if(DocumentPropertiesW(NULL,
               loc_factory_call_own_handle_val_hdl_printerHandle_x,
               prm_factory_call_bor_wChr_ptr_io_printerName_elem,
               loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x,
               loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x,
               DM_IN_BUFFER | DM_OUT_BUFFER) == IDOK) {
            int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"createDC");
            loc_factory_call_own_hdc_val_hdl_deviceContext_x = CreateDCW(NULL,
                prm_factory_call_bor_wChr_ptr_io_printerName_elem,
                NULL,
                loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x);
        }
    }
    if(!loc_factory_call_own_hdc_val_hdl_deviceContext_x)
        prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_dword_val_receipt_systemError_x =
            loc_factory_call_x_long_val_cnt_byteCount_byte > 0 && !loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x
                ? ERROR_NOT_ENOUGH_MEMORY
                : GetLastError();
    free(loc_factory_call_own_devmodew_ptr_res_printerConfiguration_x);
    ClosePrinter(loc_factory_call_own_handle_val_hdl_printerHandle_x);
    return loc_factory_call_own_hdc_val_hdl_deviceContext_x;
}

static int int_factory_call_submit_printJob_x_x_int_x(
    file_factory_call_x_recReceipt_val_als_receipt_x *prm_factory_call_bor_receipt_ptr_io_receipt_x,
    HDC prm_factory_call_bor_hdc_val_hdl_deviceContext_x,
    const wchar_t *order,
    const file_job_call_x_recJob_val_als_job_x *prm_factory_call_bor_job_ptrC_in_job_x) {
    DOCINFOW loc_factory_call_x_docinfow_val_res_documentInformation_x = {
        .cbSize = sizeof(loc_factory_call_x_docinfow_val_res_documentInformation_x), .lpszDocName = order};
    int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"startDoc");
    int loc_factory_call_x_int_val_res_printJobIdentifier_x =
        StartDocW(prm_factory_call_bor_hdc_val_hdl_deviceContext_x, &loc_factory_call_x_docinfow_val_res_documentInformation_x);
    if(loc_factory_call_x_int_val_res_printJobIdentifier_x<=0){
        prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_dword_val_receipt_systemError_x=GetLastError();
        return file_factory_call_x_int_val_cnst_startFailure_x;
    }
    prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_int_val_receipt_spoolerJobIdentifier_x =
        loc_factory_call_x_int_val_res_printJobIdentifier_x;
    int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"report");
    int status=file_factory_call_x_int_val_cnst_uncertainReceipt_x;
    if(!int_factory_call_write_receiptCheckpoint_x_x_bool_x(prm_factory_call_bor_receipt_ptr_io_receipt_x, status))
        goto lbl_factory_call_x_x_x_control_abortPrintJob_x;
    status=file_factory_call_x_int_val_cnst_uncertainPrint_x;
    for(; prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_size_val_cnt_completedPageCount_page <
          prm_factory_call_bor_receipt_ptr_io_receipt_x->pages;
        prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_size_val_cnt_completedPageCount_page++) {
        int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"startPage");
        if(StartPage(prm_factory_call_bor_hdc_val_hdl_deviceContext_x)<=0)goto lbl_factory_call_x_x_x_control_abortPrintJob_x;
        int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"draw");
        if(!ext_graphics_call_draw_stickerSheet_x_x_bool_x(prm_factory_call_bor_hdc_val_hdl_deviceContext_x,
               prm_factory_call_bor_job_ptrC_in_job_x,
               prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_size_val_cnt_completedPageCount_page))
            goto lbl_factory_call_x_x_x_control_abortPrintJob_x;
        int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"endPage");
        if(EndPage(prm_factory_call_bor_hdc_val_hdl_deviceContext_x)<=0)goto lbl_factory_call_x_x_x_control_abortPrintJob_x;
    }
    int_factory_call_set_printStage_x_x_void_x(prm_factory_call_bor_receipt_ptr_io_receipt_x,"endDoc");
    if(EndDoc(prm_factory_call_bor_hdc_val_hdl_deviceContext_x)>0){
        prm_factory_call_bor_receipt_ptr_io_receipt_x->stage="submitted";
        return 0;
    }
lbl_factory_call_x_x_x_control_abortPrintJob_x:
    prm_factory_call_bor_receipt_ptr_io_receipt_x->fld_factory_call_x_dword_val_receipt_systemError_x=GetLastError();
    prm_factory_call_bor_receipt_ptr_io_receipt_x->aborted=AbortDoc(prm_factory_call_bor_hdc_val_hdl_deviceContext_x)>0;
    return status;
}

int ext_factory_call_process_printJob_x_x_int_x(const wchar_t *printer,
    const wchar_t *order,
    const wchar_t *prm_factory_call_bor_wChr_ptrC_in_receiptPath_elem,
    const file_job_call_x_recJob_val_als_job_x *prm_factory_call_bor_job_ptrC_in_job_x,
    int status) {
    if(!prm_factory_call_bor_wChr_ptrC_in_receiptPath_elem || !*prm_factory_call_bor_wChr_ptrC_in_receiptPath_elem)return 2;
    if(!printer)printer=L"";
    if(!order)order=L"";
    if(!status && (!*printer || !*order || !prm_factory_call_bor_job_ptrC_in_job_x))status=2;
    file_factory_call_x_recReceipt_val_als_receipt_x loc_factory_call_x_receipt_val_res_receipt_x={.stage="input"};
    loc_factory_call_x_receipt_val_res_receipt_x.fld_factory_call_own_handle_val_hdl_file_x = CreateFileW(
        prm_factory_call_bor_wChr_ptrC_in_receiptPath_elem, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if(loc_factory_call_x_receipt_val_res_receipt_x.fld_factory_call_own_handle_val_hdl_file_x == INVALID_HANDLE_VALUE)
        return file_factory_call_x_int_val_cnst_receiptFailure_x;
    bool loc_factory_call_x_bool_val_flag_isSuccessful_x =
        int_factory_call_initialize_receipt_x_x_bool_x(&loc_factory_call_x_receipt_val_res_receipt_x, printer, order);
    if(loc_factory_call_x_bool_val_flag_isSuccessful_x && !status){
        loc_factory_call_x_receipt_val_res_receipt_x.pages =
            ext_graphics_call_calculate_pageCount_x_x_size_page(prm_factory_call_bor_job_ptrC_in_job_x);
        loc_factory_call_x_receipt_val_res_receipt_x.labels =
            int_job_call_calculate_stickerCount_x_x_size_elem(prm_factory_call_bor_job_ptrC_in_job_x);
        loc_factory_call_x_receipt_val_res_receipt_x.fld_factory_call_x_size_val_cnt_matrixCodeCount_elem =
            int_job_call_calculate_matrixCodeCount_x_x_size_elem(prm_factory_call_bor_job_ptrC_in_job_x);
        loc_factory_call_x_receipt_val_res_receipt_x.stage="pending";
        loc_factory_call_x_bool_val_flag_isSuccessful_x = int_factory_call_write_receiptCheckpoint_x_x_bool_x(
            &loc_factory_call_x_receipt_val_res_receipt_x, file_factory_call_x_int_val_cnst_uncertainReceipt_x);
        if(loc_factory_call_x_bool_val_flag_isSuccessful_x){
            HDC loc_factory_call_own_hdc_val_hdl_deviceContext_x =
                int_factory_call_create_printerContext_x_give_hdc_x(&loc_factory_call_x_receipt_val_res_receipt_x, (wchar_t *)printer);
            status = loc_factory_call_own_hdc_val_hdl_deviceContext_x
                         ? int_factory_call_submit_printJob_x_x_int_x(&loc_factory_call_x_receipt_val_res_receipt_x,
                               loc_factory_call_own_hdc_val_hdl_deviceContext_x,
                               order,
                               prm_factory_call_bor_job_ptrC_in_job_x)
                         : file_factory_call_x_int_val_cnst_printerFailure_x;
            if(loc_factory_call_own_hdc_val_hdl_deviceContext_x)DeleteDC(loc_factory_call_own_hdc_val_hdl_deviceContext_x);
        }
    }
    loc_factory_call_x_bool_val_flag_isSuccessful_x =
        loc_factory_call_x_bool_val_flag_isSuccessful_x &&
        int_factory_call_write_receiptCheckpoint_x_x_bool_x(&loc_factory_call_x_receipt_val_res_receipt_x, status);
    if(!CloseHandle(loc_factory_call_x_receipt_val_res_receipt_x.fld_factory_call_own_handle_val_hdl_file_x) ||
        !loc_factory_call_x_bool_val_flag_isSuccessful_x) {
        if(!loc_factory_call_x_receipt_val_res_receipt_x.fld_factory_call_x_int_val_receipt_spoolerJobIdentifier_x)
            return file_factory_call_x_int_val_cnst_receiptFailure_x;
        return status?file_factory_call_x_int_val_cnst_uncertainReceipt_x:file_factory_call_x_int_val_cnst_submissionWithoutReceipt_x;
    }
    return status;
}
