#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Налаштування дисплея: адреса 0x27, 16 стовпців, 2 рядки
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Оголошення пінів згідно з твоєю схемою
const int pirPin = 4;      // Датчик руху
const int ledPin = 2;      // Світлодіод
const int tempPin = A0;    // Датчик температури
const int lightPin = A1;   // Фоторезистор
const int potPin = A2;     // Потенціометр (регулятор температури)

void setup() {
  // Ініціалізація дисплея
  lcd.init();

  // Налаштування пінів
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);

  // Привітальне повідомлення
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  delay(1500);
  lcd.clear();
}

void loop() {
  // Зчитуємо стан датчика руху
  int motion = digitalRead(pirPin);

  if (motion == HIGH) {
    // ЯКЩО ЛЮДИНА ПРИСУТНЯ:
    digitalWrite(ledPin, HIGH); // Вмикаємо світло
    lcd.backlight();            // Вмикаємо підсвітку екрана

    // Зчитуємо дані з датчиків
    int potVal = analogRead(potPin);
    int temp = map(potVal, 0, 1023, 0, 50); // Температура з потенціометра

    int lightVal = analogRead(lightPin);
    int lightPercent = map(lightVal, 1023, 0, 0, 100); // Освітленість у %

    // Вивід на дисплей
    lcd.setCursor(0, 0);
    lcd.print("Presence: YES   ");

    lcd.setCursor(0, 1);
    lcd.print("T:");
    lcd.print(temp);
    lcd.print("C  L:");
    lcd.print(lightPercent);
    lcd.print("%    ");
  }
  else {
    // ЯКЩО ЛЮДИНИ НЕМАЄ:
    digitalWrite(ledPin, LOW);  // Вимикаємо світло

    lcd.setCursor(0, 0);
    lcd.print("Presence: NO    ");
    lcd.setCursor(0, 1);
    lcd.print("Standby Mode... ");

    // Можна вимкнути підсвітку через пару секунд, щоб економити "енергію"
    // lcd.noBacklight();
  }

  delay(200); // Невелика пауза для стабільності
}
