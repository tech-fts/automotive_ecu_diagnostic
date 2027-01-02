#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "sensor.h"

void test_sensor_data_init(void){
    SensorData sensor = {100.0f, 12.0f, 2000, 60.0f};

    sensor_data_init(&sensor);

    assert(sensor.engine_temperature == 0.0f);
    assert(sensor.battery_voltage == 0.0f);
    assert(sensor.engine_rpm == 0);
    assert(sensor.vehicle_speed == 0.0f);

    sensor_data_init(NULL);
    printf("Sensor initialization test passed.\n");
}

void test_sensor_readings(void){
    srand(1);

    for(size_t i = 0; i < 1000; i++){
        float temperature = read_engine_temperature();
        float voltage = read_battery_voltage();
        unsigned int rpm = read_engine_rpm();
        float speed = read_vehicle_speed();

        assert(temperature >= 70.0f && temperature <= 120.0f);
        assert(voltage >= 11.0f && voltage <= 14.5f);
        assert(rpm >= 800 && rpm <= 6000);
        assert(speed >= 0.0f && speed <= 180.0f);
    }

    printf("Sensor reading range tests passed.\n");
}

int main(void){
    test_sensor_data_init();
    test_sensor_readings();

    printf("All sensor tests passed.\n");
    return 0;
}
