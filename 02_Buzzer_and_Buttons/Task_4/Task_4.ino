const int buzzer = 2;

const int greenBtn = 3;
const int greenLed = 4;

const int redBtn = 5;
const int redLed = 6;

void setup() {
  pinMode(buzzer, OUTPUT);

  pinMode(greenBtn, INPUT);
  pinMode(redBtn, INPUT);

  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  digitalWrite(greenLed, LOW);
  digitalWrite(redLed, LOW);

  randomSeed(analogRead(A0));
}

void loop() {

  // вимкнути LED перед новим раундом
  digitalWrite(greenLed, LOW);
  digitalWrite(redLed, LOW);

  // випадкова пауза перед сигналом
  int waitTime = random(2000, 6000);
  delay(waitTime);

  // сигнал зумера
  tone(buzzer, 1000);
  delay(200);
  noTone(buzzer);

  // чекати хто натисне першим
  while (true) {

    if (digitalRead(greenBtn) == HIGH) {

      digitalWrite(greenLed, HIGH);
      delay(2000);
      break;
    }

    if (digitalRead(redBtn) == HIGH) {

      digitalWrite(redLed, HIGH);
      delay(2000);
      break;
    }
  }
}
