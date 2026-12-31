#include <stdio.h>
#include "diagnostic.h"

void diagnostic_init(DiagnosticData * diagnostic){
    if (diagnostic == NULL){
        printf("Failed\n");
        return;
    }

    diagnostic->temp_status = DIAGNOSTIC_NORMAL;
    diagnostic->voltage_status = DIAGNOSTIC_NORMAL;
    diagnostic->rpm_status = DIAGNOSTIC_NORMAL;
    diagnostic->speed_status = DIAGNOSTIC_NORMAL;
}

void diagnostic_check_temperature(const SensorData *sensor,DiagnosticData * diagnostic){
    if (diagnostic == NULL || sensor == NULL){
        printf("Failed");
        return;
    }

    if (sensor->engine_temperature >= 70 && sensor->engine_temperature < 100){
        diagnostic->temp_status = DIAGNOSTIC_NORMAL;
    }else if( sensor->engine_temperature >= 100 && sensor->engine_temperature <= 110){
        diagnostic->temp_status = DIAGNOSTIC_WARNING;
    }else{
        diagnostic->temp_status = DIAGNOSTIC_FAULT;
    }
}

void diagnostic_check_voltage(const SensorData *sensor,DiagnosticData * diagnostic){
    if (diagnostic == NULL || sensor == NULL){
        printf("Failed");
        return;
    }

    if( sensor->battery_voltage >= 12.5 && sensor->battery_voltage <= 14.5){
        diagnostic->voltage_status = DIAGNOSTIC_NORMAL;
    }else if( sensor->battery_voltage >= 11.5 && sensor->battery_voltage < 12.5){
        diagnostic->voltage_status = DIAGNOSTIC_WARNING;
    }else if(sensor->battery_voltage < 11.5){
        diagnostic->voltage_status = DIAGNOSTIC_FAULT;
    }else{
        diagnostic->voltage_status = DIAGNOSTIC_WARNING;
    }
}

void diagnostic_check_rpm(const SensorData *sensor,DiagnosticData * diagnostic){
    if (diagnostic == NULL || sensor == NULL){
        printf("Failed");
        return;
    }

    if(sensor->engine_rpm <= 6000){
        diagnostic->rpm_status = DIAGNOSTIC_NORMAL;
    }else if(sensor->engine_rpm > 6000 && sensor->engine_rpm <= 6500){
        diagnostic->rpm_status = DIAGNOSTIC_WARNING;
    }else if(sensor->engine_rpm > 6500){
        diagnostic->rpm_status = DIAGNOSTIC_FAULT;
    }
}

void diagnostic_check_speed(const SensorData *sensor,DiagnosticData * diagnostic){
    if (diagnostic == NULL || sensor == NULL){
        printf("Failed");
        return;
    }

    if(sensor->vehicle_speed >= 0 && sensor->vehicle_speed <= 120){
        diagnostic->speed_status = DIAGNOSTIC_NORMAL;
    }else if(sensor->vehicle_speed > 120 && sensor->vehicle_speed <= 160){
        diagnostic->speed_status = DIAGNOSTIC_WARNING;
    }else{
        diagnostic->speed_status = DIAGNOSTIC_FAULT;
    }
}