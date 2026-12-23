#ifndef ECU_H
#define ECU_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    ECU_STATUS_OK,
    ECU_STATUS_WARNING,
    ECU_STATUS_FAULT
} ECUStatus;

typedef struct {
    uint32_t ecu_id;
    ECUStatus status;
    bool initialized;
} ECU;

bool ecu_init(ECU *ecuengine, uint32_t ecu_id);

bool ecu_set_status(ECU *ecuengine, ECUStatus status);

ECUStatus ecu_get_status(const ECU *ecuengine);

bool ecu_is_initialized(const ECU *ecuengine);

#endif