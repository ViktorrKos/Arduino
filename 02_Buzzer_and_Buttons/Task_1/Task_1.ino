const byte piezoPin = 2;

int numTones = 10;

int tones[10] = {261, 271, 243, 124, 231, 231, 341, 342, 64, 123};

void setup() {
  pinMode(piezoPin, OUTPUT);
}

void loop() {
  for (int i = 0; i < numTones; i++){
    tone(piezoPin, tones[i]);
    delay(500);
  }
  noTone(piezoPin);
}
