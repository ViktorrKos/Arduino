#include <LiquidCrystal.h>

// Ініціалізація пінів (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);
}

void loop() {
  // 1. Вимкнути/Ввімкнути (як у твоєму завданні)
  lcd.noDisplay();
  delay(1000);
  lcd.display();
  delay(1000);

  // 2. Вивід тексту
  lcd.clear();
  lcd.setCursor(0, 0);
  String text = "Kostiuchyk V A";
  lcd.print(text); // Друкуємо весь текст відразу або через цикл
  delay(1000);

  // --- ОСЬ ТУТ ПОЧИНАЄТЬСЯ ЗСУВ (SCROLL) ---

  // Зсуваємо весь текст вліво на 16 позицій
  // Текст почне "йти" за лівий край екрана
  for (int i = 0; i < 16; i++) {
    lcd.scrollDisplayLeft(); // Команда зсуву на 1 символ вліво
    delay(300);              // Швидкість руху
  }

  // Зсуваємо весь текст назад вправо на 16 позицій
  // Текст повернеться на своє місце
  for (int i = 0; i < 16; i++) {
    lcd.scrollDisplayRight(); // Команда зсуву на 1 символ вправо
    delay(300);
  }

  delay(2000);
  lcd.clear();
}
