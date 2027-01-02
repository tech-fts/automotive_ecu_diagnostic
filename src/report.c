#include <stdio.h>
#include <inttypes.h>
#include "report.h"
#include "file.h"

void report_print_ecu_status(const ECU *ecu){
    if (ecu == NULL){
        return;
    }

    printf("Ecu id is %" PRIu32 "\n", ecu->ecu_id);

    ecu->initialized == true ? printf("Ecu unit is initialized!\n") : printf("Ecu unit is failed\n");

    switch(ecu->status){
        case ECU_STATUS_OK:
            printf("Ecu status is ready!!\n");
            break;
        
        case ECU_STATUS_WARNING:
            printf("Ecu status is warning!!\n");
            break;
        
        case ECU_STATUS_FAULT:
            printf("Ecu status failed\n");
            break;
        
        default:
            printf("Unknown status\n");
            break;
    }
}

void report_print_sensor_data(const SensorData *sensor){
    if(sensor == NULL){
        printf("Sensor data is unavailable.\n");
        return;
    }

    printf("Engine temperature: %.2f C\n", sensor->engine_temperature);
    printf("Battery voltage: %.2f V\n", sensor->battery_voltage);
    printf("Engine RPM: %u RPM\n", sensor->engine_rpm);
    printf("Vehicle speed: %.2f km/h\n", sensor->vehicle_speed);
}

void report_print_fault_summary(const FaultCode *faults, size_t count){
    if(faults == NULL && count > 0){
        printf("Fault data is unavailable.\n");
        return;
    }

    size_t active = 0;
    size_t cleared = 0;
    size_t unknown = 0;

    for(size_t i = 0; i < count; i++){
        if(faults[i].status == FAULT_STATUS_ACTIVE){
            active++;
        }else if(faults[i].status == FAULT_STATUS_CLEARED){
            cleared++;
        }else{
            unknown++;
        }
    }

    printf("Total fault records: %zu\n", count);
    printf("Active faults: %zu\n", active);
    printf("Cleared faults: %zu\n", cleared);
    printf("Unknown status: %zu\n", unknown);

    fault_print_all(faults, count);
}

void report_generate(const ECU *ecu, const SensorData *sensor,
                     const FaultCode *faults, size_t count){
    printf("\n========== ECU REPORT ==========\n");
    report_print_ecu_status(ecu);

    printf("\n========== SENSOR DATA ==========\n");
    report_print_sensor_data(sensor);

    printf("\n========== FAULT SUMMARY ==========\n");
    report_print_fault_summary(faults, count);
}
