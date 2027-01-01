#include "fault_code.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FaultCode faults[3];
    size_t count = 0;

    fault_code_init(NULL);
    for (size_t i = 0; i < 3; i++) {
        fault_code_init(&faults[i]);
        assert(faults[i].fault_id == 0);
        assert(faults[i].fault_code[0] == '\0');
        assert(faults[i].description[0] == '\0');
        assert(faults[i].status == FAULT_STATUS_CLEARED);
    }

    assert(!fault_code_add(NULL, 3, &count, "P0217", "Hot engine"));
    assert(!fault_code_add(faults, 3, NULL, "P0217", "Hot engine"));
    assert(!fault_code_add(faults, 3, &count, NULL, "Hot engine"));
    assert(!fault_code_add(faults, 3, &count, "P0217", NULL));
    assert(!fault_code_add(faults, 3, &count, "", "Hot engine"));
    assert(!fault_code_add(faults, 3, &count, "P0217", ""));
    assert(!fault_code_add(faults, 0, &count, "P0217", "Hot engine"));
    assert(!fault_code_add(faults, 3, &count, "12345678", "Too long"));

    char description[101];
    memset(description, 'x', sizeof(description));
    description[100] = '\0';
    assert(!fault_code_add(faults, 3, &count, "P0217", description));
    assert(count == 0);
    assert(faults[0].fault_id == 0);

    time_t before = time(NULL);
    assert(fault_code_add(faults, 3, &count, "P0217", "Hot engine"));
    time_t after = time(NULL);
    assert(count == 1);
    assert(faults[0].fault_id == 1);
    assert(strcmp(faults[0].fault_code, "P0217") == 0);
    assert(strcmp(faults[0].description, "Hot engine") == 0);
    assert(faults[0].status == FAULT_STATUS_ACTIVE);
    assert(faults[0].detected_at >= before && faults[0].detected_at <= after);

    assert(fault_code_add(faults, 3, &count, "P0562", "Low voltage"));
    assert(fault_code_get(faults, count, 1) == &faults[0]);
    assert(fault_code_get(faults, count, 2) == &faults[1]);
    assert(fault_code_get(faults, count, 99) == NULL);
    assert(fault_code_get(faults, count, 0) == NULL);
    assert(fault_code_get(faults, 0, 1) == NULL);
    assert(fault_code_get(NULL, count, 1) == NULL);

    assert(!fault_code_clear(NULL, count, 1));
    assert(!fault_code_clear(faults, 0, 1));
    assert(!fault_code_clear(faults, count, 0));
    assert(!fault_code_clear(faults, count, 99));
    assert(faults[0].status == FAULT_STATUS_ACTIVE);
    assert(faults[1].status == FAULT_STATUS_ACTIVE);
    time_t detected_at = faults[1].detected_at;
    assert(fault_code_clear(faults, count, 2));
    assert(faults[1].status == FAULT_STATUS_CLEARED);
    assert(faults[0].status == FAULT_STATUS_ACTIVE);
    assert(!fault_code_clear(faults, count, 2));
    assert(fault_code_get(faults, count, 2) == &faults[1]);
    assert(faults[1].detected_at == detected_at);
    assert(count == 2);

    description[99] = '\0';
    assert(fault_code_add(faults, 3, &count, "1234567", description));
    assert(faults[2].fault_id == 3);
    assert(strcmp(faults[2].fault_code, "1234567") == 0);
    assert(strcmp(faults[2].description, description) == 0);
    assert(!fault_code_add(faults, 3, &count, "P0001", "Full"));
    assert(count == 3);
    assert(fault_code_get(faults, count, 3) == &faults[2]);
    assert(fault_code_clear(faults, count, 3));
    assert(fault_code_clear(faults, count, 1));
    assert(!fault_code_add(faults, 3, &count, "P0001", "Still full"));
    assert(fault_code_count(count) == 3);
    assert(fault_code_count(0) == 0);

    size_t invalid_count = 4;
    assert(!fault_code_add(faults, 3, &invalid_count, "P0001", "Invalid count"));
    assert(invalid_count == 4);

    puts("Fault code tests passed.");
    return 0;
}
