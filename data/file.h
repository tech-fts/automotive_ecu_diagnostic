#ifndef FILE_H
#define FILE_H

#include "fault_code.h"

bool fault_save_csv(
    const FaultCode *faults,
    size_t count,
    const char *filename
);

bool fault_load_csv(
    FaultCode *faults,
    size_t capacity,
    size_t *count,
    const char *filename
);

bool fault_export_csv(
    const FaultCode *faults,
    size_t count,
    const char *filename
);

void fault_print_all(
    const FaultCode *faults,
    size_t count
);

#endif