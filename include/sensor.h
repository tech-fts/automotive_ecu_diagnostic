#ifndef SENSOR_H
#define SENSOR_H

typedef struct{
    float engine_temperature;
    float battery_voltage;
    unsigned int engine_rpm;
    float vehicle_speed;
}SensorData;

void sensor_data_init(SensorData *sensor);

float read_engine_temperature(void);
float read_battery_voltage(void);
unsigned int read_engine_rpm(void);
float read_vehicle_speed(void);

#endif