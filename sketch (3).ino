// Wokwi, проєкт 3: FreeRTOS на ESP32 — три задачі, черга, м'ютекс.
//   sensor_task — раз на 500 мс читає акселерометр і кладе дані в чергу (пріоритет 2)
//   print_task  — забирає дані з черги і друкує (пріоритет 1)
//   blink_task  — heartbeat-світлодіод (пріоритет 1)
// Доступ до Serial захищений м'ютексом.
// Примітка: у ESP32 розмір стека в xTaskCreate — у байтах;
// у класичній FreeRTOS на STM32 — у словах (по 4 байти).

#include <Wire.h>

const uint8_t MPU_ADDR = 0x68;
const int LED_PIN = 26;

typedef struct {
  int16_t ax, ay, az;
} accel_t;

QueueHandle_t accel_queue;       // черга між sensor_task і print_task
SemaphoreHandle_t serial_mutex;  // замок на Serial

void log_line(const char *msg) {
  xSemaphoreTake(serial_mutex, portMAX_DELAY);   // взяти замок
  Serial.println(msg);
  xSemaphoreGive(serial_mutex);                  // віддати замок
}

bool read_accel(accel_t *a) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)6) != 6) return false;
  uint8_t r[6];
  for (int i = 0; i < 6; i++) r[i] = Wire.read();
  a->ax = (int16_t)((r[0] << 8) | r[1]);
  a->ay = (int16_t)((r[2] << 8) | r[3]);
  a->az = (int16_t)((r[4] << 8) | r[5]);
  return true;
}

void sensor_task(void *arg) {
  accel_t a;
  for (;;) {                                         // задача ніколи не завершується
    if (read_accel(&a)) {
      if (xQueueSend(accel_queue, &a, 0) != pdTRUE) {
        log_line("Черга повна, дані втрачено");
      }
    } else {
      log_line("Помилка I2C");
    }
    vTaskDelay(pdMS_TO_TICKS(500));                  // заснути і віддати процесор
  }
}

void print_task(void *arg) {
  accel_t a;
  char buf[64];
  for (;;) {
    // чекаємо дані скільки завгодно; поки черга порожня, задача не займає процесор
    if (xQueueReceive(accel_queue, &a, portMAX_DELAY) == pdTRUE) {
      snprintf(buf, sizeof(buf), "ax=%d ay=%d az=%d", a.ax, a.ay, a.az);
      log_line(buf);
    }
  }
}

void blink_task(void *arg) {
  bool on = false;
  for (;;) {
    on = !on;
    digitalWrite(LED_PIN, on ? HIGH : LOW);
    vTaskDelay(pdMS_TO_TICKS(250));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Wire.begin(21, 22);

  // розбудити датчик
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission();

  accel_queue  = xQueueCreate(5, sizeof(accel_t));   // черга на 5 елементів
  serial_mutex = xSemaphoreCreateMutex();

  //           функція      назва     стек  парам. пріор. handle
  xTaskCreate(sensor_task, "sensor", 4096, NULL, 2, NULL);
  xTaskCreate(print_task,  "print",  4096, NULL, 1, NULL);
  xTaskCreate(blink_task,  "blink",  2048, NULL, 1, NULL);
}

void loop() {
  vTaskDelete(NULL);   // стандартна loop() не потрібна — видаляємо її задачу
}
