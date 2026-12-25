#include <stdio.h>
#include "sensor.h"
#include <time.h>
#include <stdlib.h>

#define TEMP_MIN 70.0f
#define TEMP_MAX 120.0f

#define BATTERY_MIN 11.0f
#define BATTERY_MAX 14.5f

#define RPM_MIN 800
#define RPM_MAX 6000

#define SPEED_MIN 0.0f
#define SPEED_MAX 180.0f


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sensor.h"

void sensor_data_init(SensorData *sensor)
{
    if (sensor == NULL) {
        printf("Failed\n");
        return;
    }

    sensor->engine_temperature = 0.0f;
    sensor->battery_voltage = 0.0f;
    sensor->engine_rpm = 0;
    sensor->vehicle_speed = 0.0f;

    srand((unsigned int)time(NULL));
}

float read_engine_temperature(void)
{
    float temperature = TEMP_MIN +
        ((float)rand() / RAND_MAX) * (TEMP_MAX - TEMP_MIN);

    return temperature;
}

float read_battery_voltage(void)
{
    float voltage = BATTERY_MIN +
        ((float)rand() / RAND_MAX) * (BATTERY_MAX - BATTERY_MIN);

    return voltage;
}

unsigned int read_engine_rpm(void)
{
    unsigned int engine_rpm = RPM_MIN +
        rand() % (RPM_MAX - RPM_MIN + 1);

    return engine_rpm;
}

float read_vehicle_speed(void)
{
    float vehicle_speed = SPEED_MIN +
        ((float)rand() / RAND_MAX) * (SPEED_MAX - SPEED_MIN);

    return vehicle_speed;
}
