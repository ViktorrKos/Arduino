const int led1 = 2;
const int led2 = 3;
const int led3 = 4;
const int buttonPin = 6;

// Пін для зумера
const int buzzerPin = 7;

// Частоти нот (у Герцах)
const int NOTE_C4 = 262; // До
const int NOTE_E4 = 330; // Мі
const int NOTE_G4 = 392; // Соль
const int NOTE_A4 = 440; // Ля

// Змінні для керування станом
bool isRunning = false;
bool lastButtonState = LOW;
int currentStep = 0;

// Змінні для таймера
unsigned long previousMillis = 0;
const long interval = 300;     // Швидкість кроку (300 мс)

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(buttonPin, INPUT);

  // Налаштовуємо пін зумера як вихід
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // 1. Читаємо поточний стан кнопки
  bool currentButtonState = digitalRead(buttonPin);

  // 2. Перевіряємо натискання кнопки
  if (currentButtonState == HIGH && lastButtonState == LOW) {
    delay(50); // Захист від брязкоту контактів

    isRunning = !isRunning; // Змінюємо стан (Увімк/Вимк)

    if (isRunning) {
      // --- Мелодія УВІМКНЕННЯ (висхідна) ---
      tone(buzzerPin, NOTE_C4, 100); delay(100);
      tone(buzzerPin, NOTE_E4, 100); delay(100);
      tone(buzzerPin, NOTE_G4, 150); delay(150);
    } else {
      // --- Мелодія ВИМКНЕННЯ (низхідна) ---
      tone(buzzerPin, NOTE_G4, 100); delay(100);
      tone(buzzerPin, NOTE_E4, 100); delay(100);
      tone(buzzerPin, NOTE_C4, 150); delay(150);

      // Гасимо всі світлодіоди
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);
      currentStep = 0;
    }
  }

  lastButtonState = currentButtonState;

  // 3. Якщо режим "Увімкнено", виконуємо ефект і граємо ноти
  if (isRunning) {
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;

      // Спочатку вимикаємо всі світлодіоди
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);

      // Вмикаємо потрібний світлодіод і відповідну ноту
      // tone(пін, частота, тривалість_звучання_в_мс)
      if (currentStep == 0) {
        digitalWrite(led1, HIGH);
        tone(buzzerPin, NOTE_C4, 150); // Нота "До"
      }
      else if (currentStep == 1) {
        digitalWrite(led2, HIGH);
        tone(buzzerPin, NOTE_E4, 150); // Нота "Мі"
      }
      else if (currentStep == 2) {
        digitalWrite(led3, HIGH);
        tone(buzzerPin, NOTE_G4, 150); // Нота "Соль"
      }
      else if (currentStep == 3) {
        digitalWrite(led2, HIGH);
        tone(buzzerPin, NOTE_A4, 150); // Нота "Ля", щоб відрізнялося від кроку 1
      }

      currentStep++;
      if (currentStep > 3) {
        currentStep = 0;
      }
    }
  }
}
