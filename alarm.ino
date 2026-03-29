// C++ code
int ledPin = 12;
const int pirPin = 2;
const int buzzPin = 10;
int pirState = LOW;
int val = 0;

// Parâmetros da sirene
const int freqMin = 800;   // Frequência mínima (Hz)
const int freqMax = 1600;  // Frequência máxima (Hz)
const int freqStep = 10;   // Incremento de frequência
const int stepDelay = 5;   // Delay entre cada passo (ms)

#define NOTE_F4  349
#define NOTE_Bb4 466
#define NOTE_Ab4 415
#define NOTE_Db5 554
#define NOTE_F3  175
#define NOTE_Bb3 233
#define NOTE_Ab3 208
#define NOTE_Db4 277
#define NOTE_REST 0

void sireneCarro() {
  for (int freq = freqMin; freq <= freqMax; freq += freqStep) {
    if (digitalRead(pirPin) == LOW) {
      noTone(buzzPin);
      return;
    }
    tone(buzzPin, freq);
    delay(stepDelay);
  }

  for (int freq = freqMax; freq >= freqMin; freq -= freqStep) {
    if (digitalRead(pirPin) == LOW) {
      noTone(buzzPin);
      return;
    }
    tone(buzzPin, freq);
    delay(stepDelay);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzPin, OUTPUT);
  pinMode(pirPin, INPUT);
}

void loop() {
  val = digitalRead(pirPin);

  if (val == HIGH) {
    digitalWrite(ledPin, HIGH);

    if (pirState == LOW) {
      Serial.println("Motion detected!");
      pirState = HIGH;
    }

    sireneCarro();

  } else {
    digitalWrite(ledPin, LOW);
    noTone(buzzPin);

    if (pirState == HIGH) {
      Serial.println("No motion.");
      pirState = LOW;
    }
  }
}