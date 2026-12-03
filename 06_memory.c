// Пам'ять без збирача сміття: статична пам'ять, стек, static у функції.
#include <stdio.h>

int counter = 0;          // статична пам'ять: живе весь час роботи програми

// ПОМИЛКА, яку не можна робити (тому закоментовано):
// int *bad(void) {
//     int local = 42;    // на стеку: зникне після виходу з функції
//     return &local;     // адреса змінної, якої вже не буде
// }

void tick(void) {
    static int calls = 0; // static у функції: значення зберігається між викликами
    calls++;
    counter += 10;
    printf("tick #%d, counter=%d\n", calls, counter);
}

int main(void) {
    tick(); tick(); tick();   // #1 10, #2 20, #3 30
    return 0;
}
