const int led1 = 2;
const int led2 = 3;
const int led3 = 4;

// Встановлюємо час затримки (швидкість "бігу" вогника) в мілісекундах
const int delayTime = 300;

void setup() {
  // Налаштовуємо всі три піни як виходи (OUTPUT)
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  // 1. Вмикаємо LED1
  digitalWrite(led1, HIGH);
  delay(delayTime);
  digitalWrite(led1, LOW);

  // 2. Вмикаємо LED2
  digitalWrite(led2, HIGH);
  delay(delayTime);
  digitalWrite(led2, LOW);

  // 3. Вмикаємо LED3
  digitalWrite(led3, HIGH);
  delay(delayTime);
  digitalWrite(led3, LOW);

  // 4. Знову вмикаємо LED2 (повернення назад)
  digitalWrite(led2, HIGH);
  delay(delayTime);
  digitalWrite(led2, LOW);
}
