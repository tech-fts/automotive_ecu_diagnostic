#include <stdio.h>
#include "ecu.h"
#include "sensor.h"
#include "diagnostic.h"
#include "fault_code.h"

int main(void){
    ECU ecuengine = {0};
    SensorData sensor;
    DiagnosticData diagnostic;
    FaultCode faults[MAX_FAULTS];
    size_t fault_count = 0;

    for (size_t i = 0; i < MAX_FAULTS; i++) {
        fault_code_init(&faults[i]);
    }
    diagnostic_init(&diagnostic);

    if(!ecu_init(&ecuengine, 1001)){
        printf("ECU initialization failed!\n");
        return 1;
    }

    printf("ECU initialized successfully!\n");

    if(ecu_is_initialized(&ecuengine)){
        printf("ECU is ready.\n");
    }else{
        printf("ECU is not initialized.\n");
        return 1;
    }

    sensor_data_init(&sensor);
    printf("sensor data initialized successfully\n");

    sensor.engine_temperature = read_engine_temperature();
    sensor.battery_voltage = read_battery_voltage();
    sensor.engine_rpm = read_engine_rpm();
    sensor.vehicle_speed = read_vehicle_speed();

    printf("==========Sensor Data============\n");

    printf("Engine Temperature: %.2f C\n", sensor.engine_temperature);
    printf("Battery Voltage: %.2f V\n", sensor.battery_voltage);
    printf("Engine RPM: %u RPM\n", sensor.engine_rpm);
    printf("Vehicle Speed: %.2f km/h\n", sensor.vehicle_speed);

    printf("=====================================\n");

    diagnostic_check_temperature(&sensor, &diagnostic);
    diagnostic_check_voltage(&sensor, &diagnostic);

    if (diagnostic.temp_status == DIAGNOSTIC_FAULT) {
        if (!fault_code_add(faults, MAX_FAULTS, &fault_count,
                            "P0217", "Engine coolant overtemperature condition")) {
            printf("Failed to store temperature fault!\n");
            return 1;
        }
    }

    if (diagnostic.voltage_status == DIAGNOSTIC_FAULT) {
        if (!fault_code_add(faults, MAX_FAULTS, &fault_count,
                            "P0562", "System voltage low")) {
            printf("Failed to store voltage fault!\n");
            return 1;
        }
    }

    ECUStatus diagnostic_status = ECU_STATUS_OK;
    if (diagnostic.temp_status == DIAGNOSTIC_FAULT ||
        diagnostic.voltage_status == DIAGNOSTIC_FAULT) {
        diagnostic_status = ECU_STATUS_FAULT;
    } else if (diagnostic.temp_status == DIAGNOSTIC_WARNING ||
               diagnostic.voltage_status == DIAGNOSTIC_WARNING) {
        diagnostic_status = ECU_STATUS_WARNING;
    }

    printf("Stored fault records: %zu\n", fault_code_count(fault_count));
    for (size_t i = 0; i < fault_count; i++) {
        const FaultCode *fault = fault_code_get(faults, fault_count, faults[i].fault_id);
        if (fault == NULL) {
            printf("Failed to retrieve fault record!\n");
            return 1;
        }

        printf("Fault %u | %s | %s | %s | Detected at: %lld\n",
               fault->fault_id, fault->fault_code, fault->description,
               fault->status == FAULT_STATUS_ACTIVE ? "ACTIVE" : "CLEARED",
               (long long)fault->detected_at);
    }

    if(!ecu_set_status(&ecuengine, diagnostic_status)){
        printf("Failed to update ECU status!\n");
        return 1;
    }

    printf("ECU status updated successfully.\n");

    ECUStatus currrent_status;

    currrent_status = ecu_get_status(&ecuengine);

    switch(currrent_status){

        case ECU_STATUS_OK:
            printf("ECU status: OK\n");
            break;

        case ECU_STATUS_WARNING:
            printf("ECU status : Warning\n");
            break;

        case ECU_STATUS_FAULT:
            printf("ECU status : FAULT\n");
            break;

        default:
            printf("ECU status : Invalid\n");
            break;
    }

    printf("ECU ID: %u\n", ecuengine.ecu_id);

    return 0;
}
