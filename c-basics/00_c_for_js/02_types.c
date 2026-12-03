// Типи фіксованого розміру, цілочисельне ділення, переповнення, приведення типів.
// Відмінність від JS: замість одного number — багато типів точного розміру.
#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t  a = 255;     // 0..255, 1 байт
    uint16_t c = 65535;   // 0..65535, 2 байти

    a = a + 1;            // переповнення беззнакового типу: стане 0
    printf("uint8_t 255 + 1 = %u\n", a);                 // 0
    printf("uint16_t max = %u\n", c);                    // 65535

    printf("7 / 2 = %d\n", 7 / 2);                       // 3 — цілочисельне ділення
    printf("7 %% 2 = %d\n", 7 % 2);                      // 1 — остача
    printf("7.0 / 2 = %.1f\n", 7.0 / 2);                 // 3.5

    printf("sizeof(uint16_t) = %zu\n", sizeof(uint16_t)); // 2
    printf("sizeof(int32_t)  = %zu\n", sizeof(int32_t));  // 4

    uint16_t big = 300;
    uint8_t small = (uint8_t)big;                        // обрізає до 1 байта
    printf("300 -> uint8_t = %u\n", small);              // 44 (300 - 256)
    return 0;
}
