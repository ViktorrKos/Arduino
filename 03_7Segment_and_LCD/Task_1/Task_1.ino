int seg_a = 3;
int seg_b = 2;
int seg_c = 6;
int seg_d = 7;
int seg_e = 8;
int seg_f = 4;
int seg_g = 5;

void setup() {
  pinMode(seg_a, OUTPUT);
  pinMode(seg_b, OUTPUT);
  pinMode(seg_c, OUTPUT);
  pinMode(seg_d, OUTPUT);
  pinMode(seg_e, OUTPUT);
  pinMode(seg_f, OUTPUT);
  pinMode(seg_g, OUTPUT);
}

// Допоміжна функція, щоб вимкнути всі сегменти одним рядком
void clearAll() {
  digitalWrite(seg_a, LOW);
  digitalWrite(seg_b, LOW);
  digitalWrite(seg_c, LOW);
  digitalWrite(seg_d, LOW);
  digitalWrite(seg_e, LOW);
  digitalWrite(seg_f, LOW);
  digitalWrite(seg_g, LOW);
}

void loop() {
  // --- ЦИФРА 4 (сегменти: b, c, f, g) ---
  clearAll();
  digitalWrite(seg_b, HIGH);
  digitalWrite(seg_c, HIGH);
  digitalWrite(seg_f, HIGH);
  digitalWrite(seg_g, HIGH);
  delay(1000);

  // --- ЦИФРА 7 (сегменти: a, b, c) ---
  clearAll();
  digitalWrite(seg_a, HIGH);
  digitalWrite(seg_b, HIGH);
  digitalWrite(seg_c, HIGH);
  delay(1000);

  // --- ЦИФРА 0 (сегменти: a, b, c, d, e, f — все крім g) ---
  clearAll();
  digitalWrite(seg_a, HIGH);
  digitalWrite(seg_b, HIGH);
  digitalWrite(seg_c, HIGH);
  digitalWrite(seg_d, HIGH);
  digitalWrite(seg_e, HIGH);
  digitalWrite(seg_f, HIGH);
  delay(1000);

  // Цифра 3
  clearAll();
  digitalWrite(seg_a, HIGH);
  digitalWrite(seg_b, HIGH);
  digitalWrite(seg_g, HIGH);
  digitalWrite(seg_c, HIGH);
  digitalWrite(seg_d, HIGH);
  delay(1000);

  //Буква С
    clearAll();
  digitalWrite(seg_a, HIGH);
  digitalWrite(seg_f, HIGH);
  digitalWrite(seg_e, HIGH);
  digitalWrite(seg_d, HIGH);
  delay(1000);

}
