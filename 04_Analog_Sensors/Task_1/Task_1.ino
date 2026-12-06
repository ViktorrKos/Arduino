// 1. Оголошення пінів
int pot = A0;
int redLed = 9; // Твій пін для світлодіода (PWM)

// Твої піни для сегментів
int seg_a = 3;
int seg_b = 2;
int seg_c = 6;
int seg_d = 7;
int seg_e = 8;
int seg_f = 4;
int seg_g = 5;

void setup() {
  Serial.begin(9600);

  // Налаштування пінів
  pinMode(pot, INPUT);
  pinMode(redLed, OUTPUT);

  pinMode(seg_a, OUTPUT);
  pinMode(seg_b, OUTPUT);
  pinMode(seg_c, OUTPUT);
  pinMode(seg_d, OUTPUT);
  pinMode(seg_e, OUTPUT);
  pinMode(seg_f, OUTPUT);
  pinMode(seg_g, OUTPUT);
}

void loop() {
  // Зчитуємо потенціометр
  int val = analogRead(pot);

  // Яскравість світлодіода (0-255)
  int brightness = map(val, 0, 1023, 0, 255);
  // Число для індикатора (0-9)
  int number = map(val, 0, 1023, 0, 9);

  // Керуємо яскравістю світлодіода
  analogWrite(redLed, brightness);

  // Вивід у консоль для перевірки
  Serial.print("Number: ");
  Serial.println(number);

  // ЛОГІКА ДЛЯ КАТОДА (HIGH = СВІТИТЬСЯ)
  if (number == 0) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, HIGH); digitalWrite(seg_f, HIGH);
    digitalWrite(seg_g, LOW);
  }
  else if (number == 1) {
    digitalWrite(seg_a, LOW);  digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, LOW);  digitalWrite(seg_e, LOW);  digitalWrite(seg_f, LOW);
    digitalWrite(seg_g, LOW);
  }
  else if (number == 2) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, LOW);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, HIGH); digitalWrite(seg_f, LOW);
    digitalWrite(seg_g, HIGH);
  }
  else if (number == 3) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, LOW);  digitalWrite(seg_f, LOW);
    digitalWrite(seg_g, HIGH);
  }
  else if (number == 4) {
    digitalWrite(seg_a, LOW);  digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, LOW);  digitalWrite(seg_e, LOW);  digitalWrite(seg_f, HIGH);
    digitalWrite(seg_g, HIGH);
  }
  else if (number == 5) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, LOW);  digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, LOW);  digitalWrite(seg_f, HIGH);
    digitalWrite(seg_g, HIGH);
  }
  else if (number == 6) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, LOW);  digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, HIGH); digitalWrite(seg_f, HIGH);
    digitalWrite(seg_g, HIGH);
  }
  else if (number == 7) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, LOW);  digitalWrite(seg_e, LOW);  digitalWrite(seg_f, LOW);
    digitalWrite(seg_g, LOW);
  }
  else if (number == 8) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, HIGH); digitalWrite(seg_f, HIGH);
    digitalWrite(seg_g, HIGH);
  }
  else if (number == 9) {
    digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
    digitalWrite(seg_d, HIGH); digitalWrite(seg_e, LOW);  digitalWrite(seg_f, HIGH);
    digitalWrite(seg_g, HIGH);
  }

  delay(30);
}
