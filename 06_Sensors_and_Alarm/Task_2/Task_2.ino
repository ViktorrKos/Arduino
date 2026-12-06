#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 11
#define DHTTYPE DHT11 // Чітко вказуємо тип датчика
#define LEDPIN 9
#define BUZZERPIN 2
#define LDRPIN A0

// Ініціалізація датчика температури Adafruit
DHT dht(DHTPIN, DHTTYPE);

// Адреса дисплея 0x27 або 0x3F
LiquidCrystal_I2C lcd(0x3F, 16, 2);

void setup() {
  pinMode(LEDPIN, OUTPUT);
  pinMode(BUZZERPIN, OUTPUT);

  // Ініціалізація периферії
  dht.begin();
  lcd.init();
  lcd.backlight();

  Serial.begin(9600);
}

void loop() {
  // Зчитування температури
  float temperature = dht.readTemperature();

  // Перевірка на помилку зчитування
  if (isnan(temperature)) {
    Serial.println("Помилка зчитування з DHT!");
    delay(2000);
    return;
  }

  // Зчитування освітлення
  int lightValue = analogRead(LDRPIN);

  // Перетворення в % (якщо 1023 - це темрява, інвертуємо діапазон на 100, 0)
  int lightPercent = map(lightValue, 0, 1023, 100, 0);

  // Вивід у Serial для відладки
  Serial.print("T: "); Serial.print(temperature);
  Serial.print(" | L: "); Serial.println(lightPercent);

  // Оновлюємо екран без lcd.clear() для уникнення мерехтіння
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1); // 1 знак після коми
  lcd.print((char)223);
  lcd.print("C "); // Пробіли затирають старі артефакти

  lcd.setCursor(0, 1);
  lcd.print("Light: ");
  lcd.print(lightPercent);
  lcd.print("% ");

  // Логіка керування (температура > 20°C ТА світло > 80%)
  if (temperature > 20.0 && lightPercent > 80) {
    digitalWrite(LEDPIN, HIGH);
    tone(BUZZERPIN, 1000);
  } else {
    digitalWrite(LEDPIN, LOW);
    noTone(BUZZERPIN);
  }

  // DHT11 вимагає паузу не менше 2 секунд між зчитуваннями
  delay(2000);
}
