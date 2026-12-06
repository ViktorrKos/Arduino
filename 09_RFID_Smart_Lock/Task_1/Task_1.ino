#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// Піни для RFID-RC522
#define RST_PIN 9
#define SS_PIN 10

// Піни для периферії (як у твоїй схемі)
#define GREEN_LED 2
#define RED_LED 3
#define BUZZER 4
#define SERVO_PIN 5

// Створення об'єктів для RFID та Серво
MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo myServo;

// ТУТ ТРЕБА ВПИСАТИ UID ТВОЄЇ ДОЗВОЛЕНОЇ КАРТКИ
// Поки що тут стоять нулі. Ми дізнаємося справжній UID через монітор порту.
byte authorizedUID[4] = {01, 02, 03, 04};

void setup() {
  Serial.begin(9600); // Запуск монітора порту
  SPI.begin();        // Ініціалізація шини SPI
  mfrc522.PCD_Init(); // Ініціалізація модуля MFRC522

  // Налаштування пінів
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Підключення сервоприводу та встановлення його в закрите положення (0 градусів)
  myServo.attach(SERVO_PIN);
  myServo.write(0);

  Serial.println("Система готова. Піднесіть картку до зчитувача...");
}

void loop() {
  // Шукаємо нові картки. Якщо нічого немає - починаємо loop спочатку
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  // Якщо картка є, пробуємо її прочитати
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Виводимо UID картки в монітор порту (щоб ти міг його скопіювати)
  Serial.print("Зчитано UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();

  // Перевіряємо, чи збігається зчитаний UID з дозволеним
  bool isAuthorized = true;
  for (byte i = 0; i < 4; i++) {
    if (mfrc522.uid.uidByte[i] != authorizedUID[i]) {
      isAuthorized = false;
      break;
    }
  }

  // Логіка реакції системи
  if (isAuthorized) {
    Serial.println("Доступ ДОЗВОЛЕНО!");
    digitalWrite(GREEN_LED, HIGH);
    myServo.write(90); // Відкриваємо замок (поворот на 90 градусів)

    delay(3000); // Чекаємо 3 секунди

    myServo.write(0); // Закриваємо замок
    digitalWrite(GREEN_LED, LOW);
  } else {
    Serial.println("Доступ ЗАБОРОНЕНО!");
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 1000); // Вмикаємо звук на частоті 1000 Гц

    delay(1500); // Чекаємо 1.5 секунди

    noTone(BUZZER); // Вимикаємо звук
    digitalWrite(RED_LED, LOW);
  }

  // Зупиняємо читання поточної картки, щоб уникнути багаторазового спрацьовування
  mfrc522.PICC_HaltA();
}
