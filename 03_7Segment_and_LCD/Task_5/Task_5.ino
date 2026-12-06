#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int btnStart = 2;   // Кнопка старту (червона)
const int btnClick = 3;   // Кнопка кліку (чорна)

int score = 0;
bool gameActive = false;
unsigned long gameStartTime;
const int gameDuration = 5000;

void setup() {
  lcd.init();
  lcd.backlight();

  // Тепер просто INPUT, бо резистори у нас на платі
  pinMode(btnStart, INPUT);
  pinMode(btnClick, INPUT);

  showStartScreen();
}

void showStartScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ready?");
  lcd.setCursor(0, 1);
  lcd.print("Score: 0");
}

void loop() {
  // 1. Старт гри (шукаємо HIGH)
  if (!gameActive && digitalRead(btnStart) == HIGH) {
    startGame();
    delay(200);
  }

  if (gameActive) {
    unsigned long timePassed = millis() - gameStartTime;
    long timeLeft = (gameDuration - timePassed) / 1000;

    if (timeLeft < 0) timeLeft = 0;

    lcd.setCursor(0, 0);
    lcd.print("Time: ");
    lcd.print(timeLeft);
    lcd.print(" sec    ");

    // Логіка кліку (шукаємо перехід з LOW у HIGH)
    static bool lastClickState = LOW;
    bool currentClickState = digitalRead(btnClick);

    if (currentClickState == HIGH && lastClickState == LOW) {
      score++;
      lcd.setCursor(7, 1);
      lcd.print(score);
      lcd.print("   ");
      delay(50);
    }
    lastClickState = currentClickState;

    if (timePassed >= gameDuration) {
      endGame();
    }
  }
}

void startGame() {
  score = 0;
  gameActive = true;
  gameStartTime = millis();
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("Score: 0");
}

void endGame() {
  gameActive = false;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Finish!");
  lcd.setCursor(0, 1);
  lcd.print("Final Score: ");
  lcd.print(score);
  delay(3000);
  showStartScreen();
}
