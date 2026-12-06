const int btn = 2;
const int buzz = 3;

bool state = false;   // false - вимкнено, true - увімкнено
int numTones = 10;

int tones[10] = {261, 271, 243, 124, 231, 231, 341, 123, 241, 134};

void setup() {
  pinMode(btn, INPUT);
  pinMode(buzz, OUTPUT);
}

void loop() {
  // запуск мелодії по натисканню
  if (digitalRead(btn) == HIGH) {
    state = !state;
    delay(200);

    // чекаємо поки кнопку відпустять
    while (digitalRead(btn) == HIGH) {
    }
  }

  if (state == true) {
    for (int i = 0; i < numTones; i++) {

      tone(buzz, tones[i]);

      // замість одного великого delay(300)
      // робимо маленькі затримки і перевіряємо кнопку
      for (int j = 0; j < 30; j++) {
        delay(10);

        if (digitalRead(btn) == HIGH) {
          state = false;
          noTone(buzz);
          delay(200);

          // чекаємо поки кнопку відпустять
          while (digitalRead(btn) == HIGH) {
          }

          break;
        }
      }

      if (state == false) {
        break;
      }
    }

    noTone(buzz);
  }
  else {
    noTone(buzz);
  }
}
