// Вправа 1. Вказівники і структури.
// & — адреса змінної, * — значення за адресою, -> — поле структури через вказівник.
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint8_t addr;   // адреса датчика на шині I2C
    int16_t temp;   // температура в десятих частках градуса
} sensor_t;

void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void set_temp(sensor_t *s, int16_t value) {
    s->temp = value;   // те саме, що (*s).temp = value
}

int main(void) {
    int x = 5, y = 10;
    swap(&x, &y);                         // передаємо адреси, а не копії
    printf("x=%d y=%d\n", x, y);          // x=10 y=5

    sensor_t bme = { .addr = 0x76, .temp = 0 };
    set_temp(&bme, 235);
    printf("addr=0x%02X temp=%d\n", bme.addr, bme.temp);   // addr=0x76 temp=235
    printf("адреса x: %p\n", (void *)&x);
    return 0;
}
