/* Simulate a spooler on a memory DC. No print queue is opened. */
#include "draw.h"
#include "factory.h"
#include <assert.h>
#include <winspool.h>
#include <wchar.h>

enum { success, setupFailure, startFailure, pageFailure, completionFailure, receiptFailure };
static int failureStage;
static unsigned checkpointCount;
BOOL WINAPI __wrap_OpenPrinterW(LPWSTR bor_name_elem, HANDLE *bor_handle, PRINTER_DEFAULTSW *bor_option) {
    *bor_handle = (HANDLE)1;
    return TRUE;
}
BOOL WINAPI __wrap_ClosePrinter(HANDLE bor_handle) {
    return TRUE;
}
LONG WINAPI __wrap_DocumentPropertiesW(HWND bor_window, HANDLE bor_handle, LPWSTR bor_name_elem,
                                       DEVMODEW *bor_output, DEVMODEW *bor_input, DWORD option) {
    if (failureStage == setupFailure)
        return -1;
    if (!option)
        return sizeof(DEVMODEW);
    if (bor_input)
        assert(bor_input->dmScale == 100 && bor_input->dmCopies == 1);
    return IDOK;
}
static HDC WINAPI create_context_give(LPCWSTR bor_driver_elem, LPCWSTR bor_device_elem, LPCWSTR bor_port_elem,
                                      const DEVMODEW *bor_configuration) {
    return CreateCompatibleDC(NULL);
}
static int WINAPI start_document(HDC bor_context, const DOCINFOW *bor_document) {
    return failureStage == startFailure ? -1 : 7;
}
static int WINAPI start_page(HDC bor_context) {
    return failureStage != pageFailure;
}
static int WINAPI end_document(HDC bor_context) {
    return failureStage != completionFailure;
}
static int WINAPI complete_stage(HDC bor_context) {
    return 1;
}
static BOOL WINAPI flush_receipt(HANDLE bor_file) {
    checkpointCount++;
    return failureStage != receiptFailure || checkpointCount != 3;
}
/* A receipt must distinguish failure before spool submission, uncertain
   submission and a completed document with a missing final acknowledgement. */
extern __typeof__(&WriteFile) __real___imp_WriteFile;
static unsigned writeCount;
static unsigned failedWriteIndex;
static BOOL WINAPI write_receipt(HANDLE bor_file, LPCVOID bor_source_byte, DWORD size_byte,
                                 LPDWORD bor_written_byte, LPOVERLAPPED bor_overlap) {
    if (++writeCount == failedWriteIndex) {
        *bor_written_byte = 0;
        return size_byte != 0;
    }
    return __real___imp_WriteFile(bor_file, bor_source_byte, size_byte, bor_written_byte, bor_overlap);
}
__typeof__(&WriteFile) __wrap___imp_WriteFile = write_receipt;

/* The linker requires these exact Win32 import slot names. */
__typeof__(&CreateDCW) __wrap___imp_CreateDCW = create_context_give;
__typeof__(&StartDocW) __wrap___imp_StartDocW = start_document;
__typeof__(&StartPage) __wrap___imp_StartPage = start_page;
__typeof__(&EndPage) __wrap___imp_EndPage = complete_stage;
__typeof__(&EndDoc) __wrap___imp_EndDoc = end_document;
__typeof__(&AbortDoc) __wrap___imp_AbortDoc = complete_stage;
__typeof__(&FlushFileBuffers) __wrap___imp_FlushFileBuffers = flush_receipt;

static int submit_order(const job_printJob *bor_job, const wchar_t *bor_printer_elem,
                        const wchar_t *bor_order_elem) {
    static unsigned orderNumber;
    wchar_t own_path_elem[MAX_PATH];
    swprintf(own_path_elem, MAX_PATH, L"build/receipt-%lu-%llu-%u.json", GetCurrentProcessId(),
             GetTickCount64(), ++orderNumber);
    checkpointCount = writeCount = 0;
    return factory_process_printJob(bor_printer_elem, bor_order_elem, own_path_elem, bor_job, 0);
}

void test_validate_printReceipt(const job_printJob *bor_job) {
    static const int expectedStatus_elem[] = {0, 20, 21, 22, 22, 25};
    for (failureStage = success; failureStage <= receiptFailure; failureStage++)
        assert(submit_order(bor_job, L"队列\\示例", L"\"批次\"\n") == expectedStatus_elem[failureStage]);
    failureStage = success;
    assert(factory_process_printJob(NULL, NULL, NULL, NULL, 0) == 2);
    assert(submit_order(bor_job, NULL, NULL) == 2);
    assert(submit_order(bor_job, L"队列", NULL) == 2);
    assert(submit_order(NULL, L"队列", L"编号") == 2);
    assert(submit_order(bor_job, L"队列", L"\"编号\"") == 0);
    unsigned totalWriteCount = writeCount;
    for (failedWriteIndex = 1; failedWriteIndex <= totalWriteCount; failedWriteIndex++) {
        int resultCode = submit_order(bor_job, L"队列", L"\"编号\"");
        assert(resultCode == (failedWriteIndex == totalWriteCount       ? 25
                              : failedWriteIndex + 1 == totalWriteCount ? 24
                                                                        : 23));
    }
    failedWriteIndex = 0;
}
