// Author: PRANESH Mugkundhan
// Project: C4-A4 Music Keyboard (ESP32 + 16x2 LCD + 6 Buttons + Buzzer)

#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(18, 5, 23, 22, 21, 19);

const int BUZZER_PIN = 16;
const int LED_PIN    = 17;
const int PWM_CH     = 0;

const int NUM_NOTES = 6;
const int notePins[NUM_NOTES] = {13, 12, 14, 27, 26, 25};
const char* noteNames[NUM_NOTES] = {"C4", "D4", "E4", "F4", "G4", "A4"};
const int noteFreqs[NUM_NOTES] = {262, 294, 330, 349, 392, 440};

int activeNote = -1;

void playTone(int freq) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  tone(BUZZER_PIN, freq);
#else
  ledcSetup(PWM_CH, freq, 8);
  ledcAttachPin(BUZZER_PIN, PWM_CH);
  ledcWrite(PWM_CH, 128);
#endif
}

void stopTone() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  noTone(BUZZER_PIN);
#else
  ledcWrite(PWM_CH, 0);
  ledcDetachPin(BUZZER_PIN);
#endif
}

void showIdleScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("MUSIC KEYBOARD");
  lcd.setCursor(0, 1);
  lcd.print("Notes: C4..A4");
}

void showPlayingNote(int idx) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Note: ");
  lcd.print(noteNames[idx]);
  lcd.setCursor(0, 1);
  lcd.print("Freq: ");
  lcd.print(noteFreqs[idx]);
  lcd.print(" Hz");
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < NUM_NOTES; i++) {
    pinMode(notePins[i], INPUT_PULLUP);
  }

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  lcd.begin(16, 2);
  showIdleScreen();
  Serial.println("Ready! Press buttons for C4, D4, E4, F4, G4, A4.");
}

void loop() {
  int pressedIndex = -1;

  for (int i = 0; i < NUM_NOTES; i++) {
    if (digitalRead(notePins[i]) == LOW) {
      pressedIndex = i;
      break;
    }
  }

  if (pressedIndex != -1) {
    if (activeNote != pressedIndex) {
      activeNote = pressedIndex;
      playTone(noteFreqs[activeNote]);
      digitalWrite(LED_PIN, HIGH);
      showPlayingNote(activeNote);
      Serial.print("Playing ");
      Serial.print(noteNames[activeNote]);
      Serial.print(" (");
      Serial.print(noteFreqs[activeNote]);
      Serial.println(" Hz)");
    }
  } else {
    if (activeNote != -1) {
      activeNote = -1;
      stopTone();
      digitalWrite(LED_PIN, LOW);
      showIdleScreen();
    }
  }

  delay(10);
}
