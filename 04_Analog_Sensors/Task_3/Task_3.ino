#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Налаштування дисплея
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Піни датчиків
const int potPin = A2;
const int lightPin = A1;

// Піни виконавчих пристроїв
const int ledPin = 2;     // Світлодіод
const int buzzerPin = 3;  // Зумер

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  delay(1000);
  lcd.clear();
}

void loop() {
  // 1. Зчитуємо дані
  int potValue = analogRead(potPin);
  int temp = map(potValue, 0, 1023, 0, 50);

  int lightValue = analogRead(lightPin);
  int lightPercent = map(lightValue, 1023, 0, 0, 100);

  // 2. Вивід на LCD
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print((char)223);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Light: ");
  lcd.print(lightPercent);
  lcd.print("%   ");

  // 3. ПЕРЕВІРКА УМОВИ (Тривога)
  if (lightPercent < 50) {
    digitalWrite(ledPin, HIGH);

    // Робимо звук "пік-пік"
    tone(buzzerPin, 1000); // Вмикаємо звук (1000 Гц)
    delay(100);            // Чекаємо трохи
    noTone(buzzerPin);     // Вимикаємо звук

    lcd.setCursor(13, 1);
    lcd.print("!!!");
  }
  else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);     // Переконатися, що зумер мовчить

    lcd.setCursor(13, 1);
    lcd.print("   ");
  }

  delay(100); // Пауза між циклами
}
