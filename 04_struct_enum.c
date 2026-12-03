// Структури, enum, typedef.
// Аналогія з TS: struct ≈ interface (лише дані), enum ≈ union-тип 'idle' | 'active' | 'error'.
// Відмінність від JS: присвоєння структури — повна копія, а не посилання.
#include <stdio.h>
#include <stdint.h>

typedef enum {
    STATE_IDLE,
    STATE_ACTIVE,
    STATE_ERROR
} state_t;

typedef struct {
    uint8_t id;
    float   battery_v;
    state_t state;
} tracker_t;

int main(void) {
    tracker_t t = { .id = 1, .battery_v = 3.7f, .state = STATE_ACTIVE };
    printf("id=%u battery=%.1fV state=%d\n", t.id, t.battery_v, t.state);

    tracker_t copy = t;     // повна копія
    copy.id = 2;
    printf("t.id=%u copy.id=%u\n", t.id, copy.id);   // 1 і 2
    return 0;
}
