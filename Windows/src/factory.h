#pragma once
#include "job.h"

int factory_print(const wchar_t *printer, const wchar_t *order, const wchar_t *report,
                  const Job *job, int status);
