// sensor.h — оголошення (як файл типів + export у TS)
#ifndef SENSOR_H          // захист від повторного підключення
#define SENSOR_H

#include <stdint.h>

#define SENSOR_ADDR 0x68  // текстова заміна до компіляції

int16_t sensor_read_temp(void);   // прототип функції

#endif
