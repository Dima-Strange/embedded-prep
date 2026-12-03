// Wokwi, проєкт 1: GPIO, переривання, UART (ESP32).
// Натискання кнопки ловить переривання (а не постійна перевірка в циклі),
// світлодіод перемикається, у Serial Monitor (UART) з'являється повідомлення.

const int LED_PIN = 26;
const int BTN_PIN = 27;

volatile bool button_pressed = false;   // змінює ISR, читає loop()
volatile uint32_t last_irq_ms = 0;
bool led_on = false;

// ISR: коротка, без Serial і затримок
void IRAM_ATTR on_button() {
  uint32_t now = millis();
  if (now - last_irq_ms > 200) {        // debounce: ігноруємо брязкіт 200 мс
    button_pressed = true;
    last_irq_ms = now;
  }
}

void setup() {
  Serial.begin(115200);                 // UART, 115200 біт/с
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);       // внутрішній pull-up: у спокої 1, при натисканні 0
  attachInterrupt(digitalPinToInterrupt(BTN_PIN), on_button, FALLING);
  Serial.println("Старт. Натисни кнопку.");
}

void loop() {
  if (button_pressed) {
    button_pressed = false;
    led_on = !led_on;
    digitalWrite(LED_PIN, led_on ? HIGH : LOW);
    Serial.printf("LED: %s\n", led_on ? "ON" : "OFF");
  }
}
