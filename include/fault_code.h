#ifndef FAULT_CODE_H
#define FAULT_CODE_H

#include <time.h>
#include <stdbool.h>
#include <stddef.h>
#define MAX_FAULTS 10

typedef enum{
    FAULT_STATUS_ACTIVE,
    FAULT_STATUS_CLEARED
} FaultStatus;

typedef struct{
    unsigned int fault_id;
    char fault_code[8];
    char description[100];
    FaultStatus status;
    time_t detected_at;
} FaultCode;

/* Initialize one record, not an entire array. */
void fault_code_init(FaultCode *fault);

/* Append with ID *count + 1; reject empty or oversized strings.
 * Supply at least capacity elements. Count includes cleared records.
 */
bool fault_code_add(FaultCode *fault, size_t capacity, size_t *count, const char *code, const char *description);

const FaultCode *fault_code_get(const FaultCode *fault, size_t count, unsigned int fault_id);

/* Preserve the record; fail for missing or already cleared faults. */
bool fault_code_clear(FaultCode *fault, size_t count, unsigned int fault_id);

size_t fault_code_count(size_t count);

#endif
