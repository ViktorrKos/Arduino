#include <LiquidCrystal_I2C.h>

// Нова розпіновка за твоїм запитом
const int BUZZER_PIN = 2;
const int BUTTON_PIN = 3;

// Налаштування LCD (адреса 0x27)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);

  // Кнопка на 3 піні (використовуємо INPUT, бо на схемі є резистор)
  pinMode(BUTTON_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  Serial.println("System Ready. Waiting for button on pin 3...");
  lcd.setCursor(0, 0);
  lcd.print("Ready! Pin 3");
}

void loop() {
  // Перевірка натискання кнопки на 3 піні
  if (digitalRead(BUTTON_PIN) == HIGH) {

    Serial.println("Starting...");
    lcd.clear();
    lcd.print("Countdown:");

    for (int seconds = 1; seconds <= 10; seconds++) {
      // Вивід у консоль
      Serial.print("Sec: ");
      Serial.println(seconds);

      // Вивід на екран
      lcd.setCursor(0, 1);
      lcd.print(seconds);
      lcd.print(" seconds ");

      // Звук на 2 піні (частота зростає від 300 до 1800 Гц)
      int frequency = 300 + (seconds * 150);
      tone(BUZZER_PIN, frequency);

      delay(500);          // Звук
      noTone(BUZZER_PIN);
      delay(500);          // Пауза (разом 1 сек)
    }

    lcd.clear();
    lcd.print("Finish!");
    delay(2000);
    lcd.clear();
    lcd.print("Ready! Pin 3");
  }
}
