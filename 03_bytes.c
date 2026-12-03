// Вправа 3. Збирання 16-бітного числа зі старшого і молодшого байта (як дані з I2C-датчика).
#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t msb = 0xFF;   // старший байт
    uint8_t lsb = 0x38;   // молодший байт

    uint16_t raw_u = (uint16_t)((msb << 8) | lsb);
    int16_t  raw_s = (int16_t)raw_u;

    printf("без знаку: %u\n", raw_u);               // 65336
    printf("зі знаком: %d\n", raw_s);               // -200
    printf("температура: %.1f C\n", raw_s / 10.0);  // -20.0
    // Якщо помилково взяти uint16_t, на морозі датчик «покаже» +6533.6 градуса.
    return 0;
}
