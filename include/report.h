#ifndef REPORT_H
#define REPORT_H

#include "ecu.h"
#include "sensor.h"
#include "fault_code.h"

void report_print_ecu_status(const ECU *ecu);

void report_print_sensor_data(const SensorData *sensor);

void report_print_fault_summary(
    const FaultCode *faults,
    size_t count
);

void report_generate(
    const ECU *ecu,
    const SensorData *sensor,
    const FaultCode *faults,
    size_t count
);

#endif