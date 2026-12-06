// Піни сегментів
int seg_a = 3;
int seg_b = 2;
int seg_c = 6;
int seg_d = 7;
int seg_e = 8;
int seg_f = 4;
int seg_g = 5;

int buttonPin = 9;
int number = 9;          // Починаємо з 9
bool lastButtonState = LOW;

void setup() {
  pinMode(seg_a, OUTPUT);
  pinMode(seg_b, OUTPUT);
  pinMode(seg_c, OUTPUT);
  pinMode(seg_d, OUTPUT);
  pinMode(seg_e, OUTPUT);
  pinMode(seg_f, OUTPUT);
  pinMode(seg_g, OUTPUT);
  pinMode(buttonPin, INPUT);
}

void clearAll() {
  digitalWrite(seg_a, LOW);
  digitalWrite(seg_b, LOW);
  digitalWrite(seg_c, LOW);
  digitalWrite(seg_d, LOW);
  digitalWrite(seg_e, LOW);
  digitalWrite(seg_f, LOW);
  digitalWrite(seg_g, LOW);
}

// --- ФУНКЦІЇ ЦИФР ---
void display9() {
  clearAll();
  digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
  digitalWrite(seg_d, HIGH); digitalWrite(seg_f, HIGH); digitalWrite(seg_g, HIGH);
}
void display7() {
  clearAll();
  digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
}
void display5() {
  clearAll();
  digitalWrite(seg_a, HIGH); digitalWrite(seg_f, HIGH); digitalWrite(seg_g, HIGH);
  digitalWrite(seg_c, HIGH); digitalWrite(seg_d, HIGH);
}
void display3() {
  clearAll();
  digitalWrite(seg_a, HIGH); digitalWrite(seg_b, HIGH); digitalWrite(seg_g, HIGH);
  digitalWrite(seg_c, HIGH); digitalWrite(seg_d, HIGH);
}
void display1() {
  clearAll();
  digitalWrite(seg_b, HIGH); digitalWrite(seg_c, HIGH);
}

void loop() {
  bool currentButtonState = digitalRead(buttonPin);

  // Перевірка натискання (перехід з LOW у HIGH)
  if (currentButtonState == HIGH && lastButtonState == LOW) {
    if (number == 1) {
      number = 9; // Якщо була 1, скидаємо до 9
    } else {
      number = number - 2; // Зменшуємо на 2
    }
    delay(200); // Трохи більша затримка, щоб уникнути подвійного спрацювання
  }
  lastButtonState = currentButtonState;

  // Відображення цифри
  if (number == 9) display9();
  else if (number == 7) display7();
  else if (number == 5) display5();
  else if (number == 3) display3();
  else if (number == 1) display1();
}
