#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Налаштування дисплея: адреса 0x27, 16 стовпців, 2 рядки
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Оголошення пінів
const int potPin = A2;    // Потенціометр для температури
const int lightPin = A1;  // Фоторезистор для освітленості

void setup() {
  // Ініціалізація дисплея
  lcd.init();
  lcd.backlight(); // Вмикаємо підсвітку

  // Початкове вітання (опціонально)
  lcd.setCursor(0, 0);
  lcd.print("System Loading...");
  delay(1000);
  lcd.clear();
}

void loop() {
  // 1. Зчитуємо дані з потенціометра та перетворюємо в градуси (наприклад, 0-50°C)
  int potValue = analogRead(potPin);
  int temp = map(potValue, 0, 1023, 0, 50);

  // 2. Зчитуємо дані з фоторезистора та перетворюємо у відсотки (0-100%)
  int lightValue = analogRead(lightPin);
  // У Wokwi фоторезистор видає 0 при світлі, тому інвертуємо діапазон
  int lightPercent = map(lightValue, 1023, 0, 0, 100);

  // --- Вивід на дисплей ---

  // Рядок 1: Температура
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print((char)223); // Символ градуса
  lcd.print("C   ");    // Пробіли в кінці очищають старі цифри

  // Рядок 2: Освітленість
  lcd.setCursor(0, 1);
  lcd.print("Light: ");
  lcd.print(lightPercent);
  lcd.print("%   ");     // Пробіли очищають старі цифри

  delay(200); // Пауза для стабільності зображення
}
