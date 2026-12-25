#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "ecu.h"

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

bool ecu_set_status(ECU *ecuengine, ECUStatus status){
    if(ecuengine == NULL){
        printf("Memory allocation failed");
        return false;
    }

    if(!ecuengine->initialized){
        return false;
    }

    if(status != ECU_STATUS_OK && status != ECU_STATUS_WARNING && status != ECU_STATUS_FAULT ){
        return false;
    }

    ecuengine->status = status;

    return true;
}

ECUStatus ecu_get_status(const ECU *ecuengine){
    if(ecuengine == NULL){
        printf("Memory allocation failed");
        return ECU_STATUS_FAULT;
    }

    if(!ecuengine->initialized){
        return ECU_STATUS_FAULT;
    }

    return ecuengine->status;
}

bool ecu_is_initialized(const ECU *ecuengine){
    if(ecuengine == NULL){
        printf("Memory allocation failed");
        return false;
    }

    return ecuengine->initialized;
}