// Вправа 2. Бітові операції — основна операція з регістрами в embedded.
// Макроси названі BIT_..., бо в CMSIS (STM32) вже є SET_BIT / CLEAR_BIT / READ_BIT.
#include <stdio.h>
#include <stdint.h>

#define BIT_SET(reg, n)    ((reg) |=  (1U << (n)))
#define BIT_CLEAR(reg, n)  ((reg) &= ~(1U << (n)))
#define BIT_TOGGLE(reg, n) ((reg) ^=  (1U << (n)))
#define BIT_READ(reg, n)   (((reg) >> (n)) & 1U)

void print_bin(uint8_t v) {
    for (int i = 7; i >= 0; i--) putchar(((v >> i) & 1) ? '1' : '0');
    putchar('\n');
}

int main(void) {
    uint8_t reg = 0;
    BIT_SET(reg, 3);    print_bin(reg);   // 00001000
    BIT_TOGGLE(reg, 0); print_bin(reg);   // 00001001
    BIT_CLEAR(reg, 3);  print_bin(reg);   // 00000001
    printf("біт 0 = %u\n", BIT_READ(reg, 0));   // 1

    // Витягнути поле з біт 6..4 байта статусу
    uint8_t status = 0xB2;                   // 1011 0010
    uint8_t field = (status >> 4) & 0x07;    // 0000 1011 & 0000 0111 = 011
    printf("поле = %u\n", field);            // 3
    return 0;
}
