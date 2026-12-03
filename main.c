// main.c — використання модуля sensor.
// Компіляція кількох файлів: gcc main.c sensor.c -o app
// (В OnlineGDB: додай файли кнопкою "New file" поруч із main.c)
#include <stdio.h>
#include "sensor.h"

int main(void) {
    printf("адреса датчика: 0x%02X\n", SENSOR_ADDR);
    printf("температура: %.1f C\n", sensor_read_temp() / 10.0);
    return 0;
}
