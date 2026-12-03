// sensor.c — реалізація
#include "sensor.h"

int16_t sensor_read_temp(void) {
    return 235;   // тут було б читання по I2C; 235 = 23.5 °C
}
