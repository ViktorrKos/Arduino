#include <DHT.h>

// Визначення пінів згідно з твоєю схемою
#define DHTPIN 4
#define DHTTYPE DHT22     // Якщо вживу буде синій датчик, зміни на DHT11
#define BUZZER_PIN 2
#define LED_PIN 3
#define LDR_PIN A0

DHT dht(DHTPIN, DHTTYPE);

// Налаштування порогів (можна підправити під умови в кімнаті)
const float HUMIDITY_THRESHOLD = 80.0;
const int LIGHT_THRESHOLD = 500;

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);

  Serial.println("--- Система моніторингу активована ---");
}

void loop() {
  // Датчик DHT потребує часу для стабільних даних (раз на 2 сек)
  delay(2000);

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  int lightLevel = analogRead(LDR_PIN);

  // Перевірка на справність датчика
  if (isnan(h) || isnan(t)) {
    Serial.println("Помилка: Датчик DHT не знайдено!");
    return;
  }

  // Виведення даних у монітор порту
  Serial.print("Темп: "); Serial.print(t); Serial.print(" C | ");
  Serial.print("Волог: "); Serial.print(h); Serial.print(" % | ");
  Serial.print("Світло: "); Serial.print(lightLevel);

  // Логіка перевірки умов (Завдання 1)
  // Якщо вологість > 80% АБО світло > 500 (імітація газу/пилу)
  if (h > HUMIDITY_THRESHOLD || lightLevel > LIGHT_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println(" -> СТАТУС: ALARM!");
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println(" -> СТАТУС: OK");
  }
}
