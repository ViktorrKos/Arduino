const int btnStart = 2;
const int buzz = 3;
const int btnStop = 4;
const int led = 5;

bool state = false;

void setup() {
  pinMode(btnStart, INPUT);
  pinMode(btnStop, INPUT);
  pinMode(buzz, OUTPUT);
  pinMode(led, OUTPUT);
}

void loop() {

  // запуск
  if (digitalRead(btnStart) == HIGH) {
    state = true;
    delay(200);
  }

  // стоп
  if (digitalRead(btnStop) == HIGH) {
    state = false;
    noTone(buzz);
    digitalWrite(led, LOW);
    delay(200);
  }

  // якщо режим увімкнений
  if (state == true) {

    digitalWrite(led, HIGH);
    tone(buzz, 1000);   // короткий звук
    delay(200);

    noTone(buzz);
    digitalWrite(led, LOW);

    // замість delay(1800)
    for (int i = 0; i < 180; i++) {
      delay(10);

      // перевіряємо кнопку вимикання
      if (digitalRead(btnStop) == HIGH) {
        state = false;
        noTone(buzz);
        digitalWrite(led, LOW);
        break;
      }
    }
  }
}
