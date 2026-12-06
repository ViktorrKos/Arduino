#define BUTTON_PIN 2
#define BUZZER_PIN 3
#define LIGHT_PIN A0
#define MIC_PIN A1

const int LIGHT_THRESHOLD = 700;
const int SOUND_THRESHOLD = 600;

bool isAlarm = false;
int displayMode = 0;

// Змінні для кнопки (тепер кнопка працює від мінуса, тому початковий стан HIGH)
bool lastButtonState = HIGH;
bool currentButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

unsigned long lastReadTime = 0;
const unsigned long readInterval = 500;

void setup() {
  Serial.begin(9600);

  // ВМИКАЄМО ВНУТРІШНІЙ РЕЗИСТОР (тепер не треба зовнішнього для кнопки!)
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LIGHT_PIN, INPUT);
  pinMode(MIC_PIN, INPUT);

  Serial.println("Система запущена! Режим налагодження.");
  Serial.println("-------------------------------------");
}

void loop() {
  // 1. КНОПКА
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != currentButtonState) {
      currentButtonState = reading;

      // Кнопка натиснута (при підключенні до землі натискання дає LOW)
      if (currentButtonState == LOW) {
        displayMode = !displayMode;
        Serial.print("\n>>> ЗМІНА НА ЕКРАНІ: ");
        Serial.println(displayMode == 0 ? "[ФОКУС НА СВІТЛО]" : "[ФОКУС НА ЗВУК]");
      }
    }
  }
  lastButtonState = reading;

  // 2. ДАТЧИКИ ТА ЛОГІКА
  if (millis() - lastReadTime >= readInterval) {
    lastReadTime = millis();

    int lightValue = analogRead(LIGHT_PIN);
    int soundValue = analogRead(MIC_PIN);

    // Перевірка тривоги
    if (lightValue > LIGHT_THRESHOLD || soundValue > SOUND_THRESHOLD) {
      isAlarm = true;
      digitalWrite(BUZZER_PIN, HIGH);
    } else {
      isAlarm = false;
      digitalWrite(BUZZER_PIN, LOW);
    }

    // ВИВОДИМО ОБИДВА ПАРАМЕТРИ ОДНОЧАСНО ЩОБ БАЧИТИ ВСЮ КАРТИНУ
    Serial.print("Світло: ");
    Serial.print(lightValue);
    Serial.print(" | Звук: ");
    Serial.print(soundValue);

    if (isAlarm) {
      Serial.print(" >>> ТРИВОГА! ");
      // Підказуємо, який саме датчик викликав тривогу
      if (lightValue > LIGHT_THRESHOLD) Serial.print("[Світло зависоке] ");
      if (soundValue > SOUND_THRESHOLD) Serial.print("[Звук зависокий]");
      Serial.println();
    } else {
      Serial.println(" >>> Норма");
    }
  }
}
