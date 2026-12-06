#include <Servo.h>

Servo myServo;

// Піни датчиків та приводу
const int potPin = A0;   // Потенціометр
const int lightPin = A1; // Фоторезистор
const int servoPin = 3;  // Сервопривід

// НОВІ ПІНИ
const int ledPin = 4;    // Світлодіод сповіщення
const int buzzerPin = 2;  // Зумер (пищалка)

// Налаштування логіки
int total90DegTurns = 0;
int lastRecordedAngle = 0;
const int lightThreshold = 300; // Поріг темряви

bool isPaused = false;
unsigned long lastBlinkTime = 0;
bool ledState = LOW;

void setup() {
  myServo.attach(servoPin);

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
  Serial.println("=== СИСТЕМА ЗАПУЩЕНА (СЕРВО + СВІТЛО + ЗВУК) ===");

  // Тестовий писк при старті системи
  digitalWrite(ledPin, HIGH);
  tone(buzzerPin, 1000, 200); // Пищимо 200 мс на частоті 1000 Гц
  delay(200);
  digitalWrite(ledPin, LOW);
}

void loop() {
  int lightValue = analogRead(lightPin); // Зчитуємо рівень світла

  if (lightValue < lightThreshold) {
    // === РЕЖИМ АВАРІЙНОЇ ПАУЗИ ===
    if (!isPaused) {
      isPaused = true;
      Serial.println("\n[УВАГА] Низьке освітлення — ПАУЗА РОБОТИ!");
    }

    // ТРИВОЖНЕ БЛИМАННЯ СВІТЛОДІОДА ТА ЗВУК (без використання delay)
    unsigned long currentMillis = millis();
    if (currentMillis - lastBlinkTime >= 400) { // Кожні 400 мс змінюємо стан
      lastBlinkTime = currentMillis;
      ledState = !ledState;
      digitalWrite(ledPin, ledState);

      if (ledState) {
        tone(buzzerPin, 600, 150); // Тривожний писк (600 Гц, 150 мс)
      }
    }

  } else {
    // === НОРМАЛЬНИЙ РОБОЧИЙ РЕЖИМ ===
    if (isPaused) {
      isPaused = false;
      digitalWrite(ledPin, HIGH); // Повертаємо стабільне світло роботи
      noTone(buzzerPin);          // Вимикаємо тривогу
      Serial.println("\n>>> Освітлення нормувалось. Роботу відновлено. <<<");
    }

    // Світлодіод просто горить, показуючи нормальну роботу системи
    digitalWrite(ledPin, HIGH);

    int potValue = analogRead(potPin);
    int currentAngle = map(potValue, 0, 1023, 0, 180);

    myServo.write(currentAngle);

    // Логіка підрахунку поворотів на 90 градусів
    if (abs(currentAngle - lastRecordedAngle) >= 90) {
      total90DegTurns++;
      lastRecordedAngle = currentAngle;

      Serial.print("[ФІКСАЦІЯ] Поворот на 90°! Загалом: ");
      Serial.println(total90DegTurns);

      // КОРОТКИЙ ЗВУКОВИЙ СИГНАЛ ПІДТВЕРДЖЕННЯ
      tone(buzzerPin, 1800, 40); // Швидкий "клік" (1800 Гц, 40 мс)
    }

    // Моніторинг стану кожні 500 мс
    static unsigned long lastLog = 0;
    if (millis() - lastLog > 500) {
      Serial.print("Світло: "); Serial.print(lightValue);
      Serial.print(" | Кут: "); Serial.print(currentAngle);
      Serial.print("° | Фіксацій 90°: "); Serial.println(total90DegTurns);
      lastLog = millis();
    }
  }

  delay(20); // Стабілізація
}
