#include <LiquidCrystal_I2C.h>

// Вказуємо адресу I2C (зазвичай 0x27) та розмір екрана (16 стовпців, 2 рядки)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();          // Ініціалізація екрана
  lcd.backlight();     // Вмикаємо підсвітку
  lcd.setCursor(0, 0); // Ставимо курсор (стовпець 0, рядок 0)
  lcd.print("Kostiuchyk V A");
}

void loop() {
  // Тут нічого не потрібно для статичного тексту
}
