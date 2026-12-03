// Wokwi, проєкт 2: читання акселерометра MPU6050 по I2C без бібліотеки датчика
// + простий детектор удару (як датчики удару/руху в GPS-трекерах).
//
// Регістри MPU6050 (з даташита):
//   WHO_AM_I   0x75 — має повернути 0x68
//   PWR_MGMT_1 0x6B — після ввімкнення датчик спить; запис 0x00 будить
//   ACCEL_XOUT_H 0x3B.. — 6 байтів: X, Y, Z по 2 байти (старший, молодший)
// Адреса датчика на шині — 0x68 (не плутати з адресою регістра).

#include <Wire.h>
#include <math.h>

const uint8_t MPU_ADDR     = 0x68;
const uint8_t REG_WHO_AM_I = 0x75;
const uint8_t REG_PWR_MGMT = 0x6B;
const uint8_t REG_ACCEL_X  = 0x3B;
const int     LED_PIN      = 26;
const float   SHOCK_G      = 2.0;   // поріг удару в g

// Запис одного регістра. 0 = датчик відповів ACK
uint8_t write_reg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission();
}

// Читання кількох регістрів підряд
bool read_regs(uint8_t reg, uint8_t *buf, uint8_t len) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;   // false = repeated start
  if (Wire.requestFrom(MPU_ADDR, len) != len) return false;
  for (uint8_t i = 0; i < len; i++) buf[i] = Wire.read();
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Wire.begin(21, 22);   // SDA, SCL

  uint8_t who = 0;
  if (!read_regs(REG_WHO_AM_I, &who, 1)) {
    Serial.println("Датчик не відповідає (NACK). Перевір дроти і адресу.");
    while (true) delay(1000);
  }
  Serial.printf("WHO_AM_I = 0x%02X (очікуємо 0x68)\n", who);

  write_reg(REG_PWR_MGMT, 0x00);   // розбудити датчик
}

void loop() {
  uint8_t raw[6];
  if (read_regs(REG_ACCEL_X, raw, 6)) {
    int16_t ax = (int16_t)((raw[0] << 8) | raw[1]);
    int16_t ay = (int16_t)((raw[2] << 8) | raw[3]);
    int16_t az = (int16_t)((raw[4] << 8) | raw[5]);
    // у режимі за замовчуванням 16384 одиниці = 1 g
    float gx = ax / 16384.0, gy = ay / 16384.0, gz = az / 16384.0;
    float total = sqrt(gx * gx + gy * gy + gz * gz);   // у спокої ≈ 1 g
    Serial.printf("ax=%.2fg ay=%.2fg az=%.2fg |a|=%.2fg\n", gx, gy, gz, total);

    if (total > SHOCK_G) {
      Serial.println("УДАР!");
      digitalWrite(LED_PIN, HIGH);
      delay(1000);
      digitalWrite(LED_PIN, LOW);
    }
  } else {
    Serial.println("Помилка читання");
  }
  delay(500);
}
