#include "fault_code.h"

#include <limits.h>
#include <string.h>

void fault_code_init(FaultCode *fault)
{
    if (fault == NULL) {
        return;
    }

    fault->fault_id = 0;
    fault->fault_code[0] = '\0';
    fault->description[0] = '\0';
    fault->status = FAULT_STATUS_CLEARED;
    fault->detected_at = time(NULL);
}

bool fault_code_add(FaultCode *fault, size_t capacity, size_t *count,
                    const char *code, const char *description)
{
    if (fault == NULL || count == NULL || code == NULL || description == NULL) {
        return false;
    }

    if (*count >= capacity || *count >= UINT_MAX) {
        return false;
    }

    size_t code_length = strlen(code);
    size_t description_length = strlen(description);
    if (code_length == 0 || code_length >= sizeof(fault->fault_code) ||
        description_length == 0 || description_length >= sizeof(fault->description)) {
        return false;
    }

    FaultCode new_fault = {0};
    new_fault.fault_id = (unsigned int)(*count + 1);
    memcpy(new_fault.fault_code, code, code_length + 1);
    memcpy(new_fault.description, description, description_length + 1);
    new_fault.status = FAULT_STATUS_ACTIVE;
    new_fault.detected_at = time(NULL);

    fault[*count] = new_fault;
    (*count)++;
    return true;
}

const FaultCode *fault_code_get(const FaultCode *fault, size_t count,
                               unsigned int fault_id)
{
    if (fault == NULL || fault_id == 0) {
        return NULL;
    }

    for (size_t i = 0; i < count; i++) {
        if (fault[i].fault_id == fault_id) {
            return &fault[i];
        }
    }

    return NULL;
}

bool fault_code_clear(FaultCode *fault, size_t count, unsigned int fault_id)
{
    if (fault == NULL || fault_id == 0) {
        return false;
    }

    for (size_t i = 0; i < count; i++) {
        if (fault[i].fault_id == fault_id) {
            if (fault[i].status == FAULT_STATUS_CLEARED) {
                return false;
            }

            fault[i].status = FAULT_STATUS_CLEARED;
            return true;
        }
    }

    return false;
}

size_t fault_code_count(size_t count)
{
    return count;
}
