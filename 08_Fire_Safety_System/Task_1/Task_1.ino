#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- НАЛАШТУВАННЯ ПІНІВ ---
#define DHTPIN 2
#define DHTTYPE DHT22     // Залишаємо DHT22 для Wokwi

#define BUZZER_PIN 3
#define BUTTON_PIN 4

#define LED_R 11
#define LED_G 10
#define LED_B 9

#define LIGHT_PIN A0

// --- МЕЖІ СПРАЦЬОВУВАННЯ ТРИВОГИ (ЧЕРВОНИЙ) ---
const float TEMP_ALERT = 30.0; // Більше 30 - пожежа
const float HUM_ALERT  = 20.0; // Менше 20% - пожежа
const int LIGHT_ALERT  = 800;  // Більше або дорівнює 800 - спалах/пожежа

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

bool firePanic = false;

void setup() {
  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  pinMode(BUTTON_PIN, INPUT);

  dht.begin();
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SYSTEM ZAPUSK...");
  setRGB(0, 255, 0); // Зелений при запуску
  delay(1500);
  lcd.clear();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int lightLevel = analogRead(LIGHT_PIN);

  // Діагностика в монітор порту
  Serial.print("Temp: "); Serial.print(t);
  Serial.print(" C | Volog: "); Serial.print(h);
  Serial.print(" % | Svitlo: "); Serial.println(lightLevel);

  // Перевірка кнопки (скидання тривоги)
  if (digitalRead(BUTTON_PIN) == HIGH) {
    if (firePanic) {
      firePanic = false;
      noTone(BUZZER_PIN);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(" SKYDANNYA... ");
      delay(1000);
      lcd.clear();
    }
  }

  // Перевірка на збій датчика
  if (isnan(t) || isnan(h)) {
    lcd.setCursor(0, 0);
    lcd.print("POMYLKA DATCHYKA");
    setRGB(255, 0, 255); // Фіолетовий - помилка
    return;
  }

  // --- 1. ЛОГІКА ТРИВОГИ (ЧЕРВОНИЙ) ---
  // Якщо хоча б один параметр вийшов за критичну межу, або паніка вже активована
  if (t > TEMP_ALERT || h < HUM_ALERT || lightLevel >= LIGHT_ALERT || firePanic) {
    firePanic = true;

    lcd.setCursor(0, 0);
    lcd.print("!!! POZHEZHA !!!");
    lcd.setCursor(0, 1);
    lcd.print("   NEBEZPEKA!   ");

    setRGB(255, 0, 0); // Червоний
    tone(BUZZER_PIN, 1200);
    delay(150);
    setRGB(0, 0, 0);
    tone(BUZZER_PIN, 800);
    delay(150);
  }

  // --- 2. ЛОГІКА ІДЕАЛЬНОГО СТАНУ (ЗЕЛЕНИЙ) ---
  // Тільки якщо ВСІ три параметри в ідеальних межах
  else if (t <= 15.0 && h > 40.0 && lightLevel < 500) {
    noTone(BUZZER_PIN);
    setRGB(0, 255, 0);  // Зелений

    lcd.setCursor(0, 0);
    lcd.print("T:"); lcd.print((int)t);
    lcd.print("C  VOLOG:"); lcd.print((int)h); lcd.print("% ");

    lcd.setCursor(0, 1);
    lcd.print("STAN: IDEALNO   ");
    delay(300);
  }

  // --- 3. ЛОГІКА НОРМИ (СИНІЙ) ---
  // Всі інші безпечні (не критичні) стани, що не дотягують до "Ідеалу"
  else {
    noTone(BUZZER_PIN);
    setRGB(0, 0, 255);  // Синій

    lcd.setCursor(0, 0);
    lcd.print("T:"); lcd.print((int)t);
    lcd.print("C  VOLOG:"); lcd.print((int)h); lcd.print("% ");

    lcd.setCursor(0, 1);
    lcd.print("STAN: NORMA     ");
    delay(300);
  }
}

// Функція для встановлення кольору
void setRGB(int r, int g, int b) {
  analogWrite(LED_R, r);
  analogWrite(LED_G, g);
  analogWrite(LED_B, b);
}
