// Вправа 4. Кільцевий буфер — класична структура для прийому байтів з UART у перериванні.
// Тести покривають граничні випадки: повний буфер, порожній буфер, перехід через кінець масиву.
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BUF_SIZE 8

typedef struct {
    uint8_t data[BUF_SIZE];
    uint8_t head;    // куди писати наступний байт
    uint8_t tail;    // звідки читати наступний байт
    uint8_t count;   // скільки байтів зараз у буфері
} ring_t;

bool rb_push(ring_t *rb, uint8_t byte) {
    if (rb->count == BUF_SIZE) return false;   // повний
    rb->data[rb->head] = byte;
    rb->head = (rb->head + 1) % BUF_SIZE;      // по колу
    rb->count++;
    return true;
}

bool rb_pop(ring_t *rb, uint8_t *out) {
    if (rb->count == 0) return false;          // порожній
    *out = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % BUF_SIZE;
    rb->count--;
    return true;
}

int main(void) {
    ring_t rb = {0};
    uint8_t v = 0;   // у C неініціалізована змінна містить сміття — ініціалізуємо явно

    // Тест 1: заповнити до кінця, 9-й запис має не пройти
    for (int i = 0; i < 8; i++) rb_push(&rb, i);
    printf("9-й push: %s\n", rb_push(&rb, 99) ? "FAIL" : "OK");

    // Тест 2: прочитати все в правильному порядку
    for (int i = 0; i < 8; i++) { rb_pop(&rb, &v); printf("%u ", v); }
    printf("\n");

    // Тест 3: читання з порожнього
    printf("pop з порожнього: %s\n", rb_pop(&rb, &v) ? "FAIL" : "OK");

    // Тест 4: перехід через кінець масиву
    for (int i = 0; i < 5; i++) rb_push(&rb, i);
    for (int i = 0; i < 3; i++) rb_pop(&rb, &v);
    for (int i = 5; i < 11; i++) rb_push(&rb, i);
    while (rb_pop(&rb, &v)) printf("%u ", v);
    printf("\n");
    return 0;
}
// Питання для роздумів: що станеться, якщо rb_push викликається з переривання,
// а rb_pop — з основного коду одночасно? (count змінюють обидва: потрібні volatile
// і критична секція або окремі лічильники для запису й читання.)
