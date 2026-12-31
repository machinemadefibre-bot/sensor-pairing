#pragma once
#include "job.h"

int factory_process_printJob(const wchar_t *bor_printerName_elem, const wchar_t *bor_orderNumber_elem,
                             const wchar_t *bor_receiptPath_elem, const job_printJob *bor_job,
                             int printStatus);
