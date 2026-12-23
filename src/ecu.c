#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

bool ecu_init(ECU *ecuengine, uint32_t ecu_id){
    if(ecuengine == NULL){
        printf("Memory allocation failed");
        return false;
    }

    ecuengine->ecu_id = ecu_id;
    ecuengine->status = ECU_STATUS_OK;
    ecuengine->initialized = true;

    return true;
}