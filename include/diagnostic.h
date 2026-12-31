#ifndef DIAGNOSTIC_H
#define DIAGNOSTIC_H

#include "sensor.h"

typedef enum {
    DIAGNOSTIC_NORMAL,
    DIAGNOSTIC_WARNING,
    DIAGNOSTIC_FAULT
} DiagnosticStatus;

typedef struct {
    DiagnosticStatus temp_status;
    DiagnosticStatus voltage_status;
    DiagnosticStatus rpm_status;
    DiagnosticStatus speed_status;
} DiagnosticData;

void diagnostic_init(DiagnosticData * diagnostic);

void diagnostic_check_temperature(const SensorData *sensor,DiagnosticData * diagnostic);
void diagnostic_check_voltage(const SensorData *sensor,DiagnosticData * diagnostic);
void diagnostic_check_rpm(const SensorData *sensor,DiagnosticData * diagnostic);
void diagnostic_check_speed(const SensorData *sensor,DiagnosticData * diagnostic);

#endif