const int led1 = 2;
const int led2 = 3;
const int led3 = 4;

// Пін для кнопки
const int buttonPin = 6;

// Змінні для керування станом
bool isRunning = false;        // Стан системи: увімкнено (true) чи вимкнено (false)
bool lastButtonState = LOW;    // Попередній стан кнопки для відстеження натискання
int currentStep = 0;           // Поточний крок ефекту (від 0 до 3)

// Змінні для таймера (заміна delay)
unsigned long previousMillis = 0;
const long interval = 300;     // Швидкість "бігу" (затримка 300 мс)

void setup() {
  // Налаштовуємо піни світлодіодів як виходи
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  // Налаштовуємо пін кнопки як вхід
  pinMode(buttonPin, INPUT);
}

void loop() {
  // 1. Читаємо поточний стан кнопки
  bool currentButtonState = digitalRead(buttonPin);

  // 2. Перевіряємо, чи була кнопка щойно натиснута (перехід з LOW на HIGH)
  if (currentButtonState == HIGH && lastButtonState == LOW) {
    delay(50); // Захист від брязкоту контактів (debounce)

    isRunning = !isRunning; // Змінюємо стан на протилежний (Увімк/Вимк)

    // Якщо ефект щойно вимкнули, одразу гасимо всі світлодіоди
    if (!isRunning) {
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);
      currentStep = 0; // Скидаємо цикл на початок
    }
  }

  // Зберігаємо стан кнопки для наступного циклу
  lastButtonState = currentButtonState;

  // 3. Якщо режим "Увімкнено", виконуємо ефект
  if (isRunning) {
    unsigned long currentMillis = millis(); // Отримуємо поточний час

    // Перевіряємо, чи пройшло достатньо часу (300 мс) для наступного кроку
    if (currentMillis - previousMillis >= interval) {
      // Зберігаємо час останнього оновлення
      previousMillis = currentMillis;

      // Спочатку вимикаємо всі світлодіоди
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);

      // Вмикаємо один потрібний світлодіод залежно від кроку
      if (currentStep == 0) digitalWrite(led1, HIGH);
      else if (currentStep == 1) digitalWrite(led2, HIGH);
      else if (currentStep == 2) digitalWrite(led3, HIGH);
      else if (currentStep == 3) digitalWrite(led2, HIGH);

      // Переходимо до наступного кроку
      currentStep++;

      // Якщо кроки закінчилися (LED1 -> LED2 -> LED3 -> LED2), починаємо знову
      if (currentStep > 3) {
        currentStep = 0;
      }
    }
  }
}
