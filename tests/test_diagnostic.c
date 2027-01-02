#include <assert.h>
#include <stdio.h>
#include "diagnostic.h"

void test_diagnostic_init(void){
    DiagnosticData diagnostic = {
        DIAGNOSTIC_FAULT, DIAGNOSTIC_FAULT,
        DIAGNOSTIC_FAULT, DIAGNOSTIC_FAULT
    };

    diagnostic_init(&diagnostic);

    assert(diagnostic.temp_status == DIAGNOSTIC_NORMAL);
    assert(diagnostic.voltage_status == DIAGNOSTIC_NORMAL);
    assert(diagnostic.rpm_status == DIAGNOSTIC_NORMAL);
    assert(diagnostic.speed_status == DIAGNOSTIC_NORMAL);

    diagnostic_init(NULL);
    printf("Diagnostic initialization test passed.\n");
}

void test_temperature(void){
    SensorData sensor = {0};
    DiagnosticData diagnostic;
    diagnostic_init(&diagnostic);

    float values[] = {69.9f, 70.0f, 99.9f, 100.0f, 110.0f, 110.1f};
    DiagnosticStatus expected[] = {
        DIAGNOSTIC_FAULT, DIAGNOSTIC_NORMAL, DIAGNOSTIC_NORMAL,
        DIAGNOSTIC_WARNING, DIAGNOSTIC_WARNING, DIAGNOSTIC_FAULT
    };

    for(size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++){
        sensor.engine_temperature = values[i];
        diagnostic_check_temperature(&sensor, &diagnostic);
        assert(diagnostic.temp_status == expected[i]);
        assert(diagnostic.voltage_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.rpm_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.speed_status == DIAGNOSTIC_NORMAL);
    }

    printf("Temperature diagnostic tests passed.\n");
}

void test_voltage(void){
    SensorData sensor = {0};
    DiagnosticData diagnostic;
    diagnostic_init(&diagnostic);

    float values[] = {11.4f, 11.5f, 12.4f, 12.5f, 14.5f, 14.6f};
    DiagnosticStatus expected[] = {
        DIAGNOSTIC_FAULT, DIAGNOSTIC_WARNING, DIAGNOSTIC_WARNING,
        DIAGNOSTIC_NORMAL, DIAGNOSTIC_NORMAL, DIAGNOSTIC_WARNING
    };

    for(size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++){
        sensor.battery_voltage = values[i];
        diagnostic_check_voltage(&sensor, &diagnostic);
        assert(diagnostic.voltage_status == expected[i]);
        assert(diagnostic.temp_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.rpm_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.speed_status == DIAGNOSTIC_NORMAL);
    }

    printf("Voltage diagnostic tests passed.\n");
}

void test_rpm(void){
    SensorData sensor = {0};
    DiagnosticData diagnostic;
    diagnostic_init(&diagnostic);

    unsigned int values[] = {0, 5999, 6000, 6001, 6500, 6501};
    DiagnosticStatus expected[] = {
        DIAGNOSTIC_NORMAL, DIAGNOSTIC_NORMAL, DIAGNOSTIC_NORMAL,
        DIAGNOSTIC_WARNING, DIAGNOSTIC_WARNING, DIAGNOSTIC_FAULT
    };

    for(size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++){
        sensor.engine_rpm = values[i];
        diagnostic_check_rpm(&sensor, &diagnostic);
        assert(diagnostic.rpm_status == expected[i]);
        assert(diagnostic.temp_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.voltage_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.speed_status == DIAGNOSTIC_NORMAL);
    }

    printf("RPM diagnostic tests passed.\n");
}

void test_speed(void){
    SensorData sensor = {0};
    DiagnosticData diagnostic;
    diagnostic_init(&diagnostic);

    float values[] = {-0.1f, 0.0f, 119.9f, 120.0f, 120.1f, 160.0f, 160.1f};
    DiagnosticStatus expected[] = {
        DIAGNOSTIC_FAULT, DIAGNOSTIC_NORMAL, DIAGNOSTIC_NORMAL,
        DIAGNOSTIC_NORMAL, DIAGNOSTIC_WARNING, DIAGNOSTIC_WARNING,
        DIAGNOSTIC_FAULT
    };

    for(size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++){
        sensor.vehicle_speed = values[i];
        diagnostic_check_speed(&sensor, &diagnostic);
        assert(diagnostic.speed_status == expected[i]);
        assert(diagnostic.temp_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.voltage_status == DIAGNOSTIC_NORMAL);
        assert(diagnostic.rpm_status == DIAGNOSTIC_NORMAL);
    }

    printf("Speed diagnostic tests passed.\n");
}

void test_null_inputs(void){
    SensorData sensor = {0};
    DiagnosticData diagnostic = {
        DIAGNOSTIC_WARNING, DIAGNOSTIC_WARNING,
        DIAGNOSTIC_WARNING, DIAGNOSTIC_WARNING
    };

    diagnostic_check_temperature(NULL, &diagnostic);
    diagnostic_check_voltage(NULL, &diagnostic);
    diagnostic_check_rpm(NULL, &diagnostic);
    diagnostic_check_speed(NULL, &diagnostic);

    assert(diagnostic.temp_status == DIAGNOSTIC_WARNING);
    assert(diagnostic.voltage_status == DIAGNOSTIC_WARNING);
    assert(diagnostic.rpm_status == DIAGNOSTIC_WARNING);
    assert(diagnostic.speed_status == DIAGNOSTIC_WARNING);

    diagnostic_check_temperature(&sensor, NULL);
    diagnostic_check_voltage(&sensor, NULL);
    diagnostic_check_rpm(&sensor, NULL);
    diagnostic_check_speed(&sensor, NULL);

    printf("\nNull input tests passed.\n");
}

int main(void){
    test_diagnostic_init();
    test_temperature();
    test_voltage();
    test_rpm();
    test_speed();
    test_null_inputs();

    printf("All diagnostic tests passed.\n");
    return 0;
}
