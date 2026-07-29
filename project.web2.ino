const int buttonPin1 = 50; 
const int ledPin1 = 51;

const int buttonPin2 = 52;
const int ledPin2 = 53;

const int buttonPin3 = 48;
const int ledPin3 = 49;

const int buttonPin4 = 46;
const int ledPin4 = 47;

const int buzzerPin = 11;

// System 2
const int modeButtonPin = 30;
const int extraLed1 = 31;
const int extraLed2 = 32;
const int extraLed3 = 33;
const int extraLed4 = 34;
const int extraLed5 = 35;

int winner = 0;
int lastSentWinner = 0;

unsigned long winnerStartTime = 0;
unsigned long firstBuzzStartTime = 0;
unsigned long finalStageStartTime = 0;

const unsigned long lightDuration = 20000;   // 20 seconds
const unsigned long buzzerDuration = 1000;   // 1 second
const unsigned long debounceDelay = 50;      // debounce

bool firstBuzzActive = false;
bool finalStageActive = false;

bool lastReading1 = HIGH;
bool lastReading2 = HIGH;
bool lastReading3 = HIGH;
bool lastReading4 = HIGH;

unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long lastDebounceTime3 = 0;
unsigned long lastDebounceTime4 = 0;

// System 2 variables
const unsigned long extraLedDuration = 3000;   // 3 seconds
const unsigned long multiPressDelay = 500;     // max delay for double press

int extraPressCount = 0;
bool waitingSecondPress = false;
bool extraLedsActive = false;
bool lastModeButtonState = HIGH;

unsigned long firstPressTime = 0;
unsigned long extraLedStartTime = 0;

void resetSystem1() {
  winner = 0;
  lastSentWinner = 0;
  firstBuzzActive = false;
  finalStageActive = false;

  digitalWrite(ledPin1, LOW);
  digitalWrite(ledPin2, LOW);
  digitalWrite(ledPin3, LOW);
  digitalWrite(ledPin4, LOW);
  digitalWrite(buzzerPin, LOW);

  Serial.println("RESET");
}

void resetExtraSystem() {
  extraPressCount = 0;
  waitingSecondPress = false;
  extraLedsActive = false;

  digitalWrite(extraLed1, LOW);
  digitalWrite(extraLed2, LOW);
  digitalWrite(extraLed3, LOW);
  digitalWrite(extraLed4, LOW);
  digitalWrite(extraLed5, LOW);
}

void resetAllSystems() {
  resetSystem1();
  resetExtraSystem();
}

bool buttonPressed(int pin, bool &lastReading, unsigned long &lastDebounceTime) {
  bool reading = digitalRead(pin);

  if (reading != lastReading) {
    lastDebounceTime = millis();
    lastReading = reading;
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading == LOW) {
      return true;
    }
  }

  return false;
}

void activateExtraLedsPattern() {
  extraLedsActive = true;
  extraLedStartTime = millis();

  if (extraPressCount == 1) {
    digitalWrite(extraLed1, HIGH);
    digitalWrite(extraLed2, HIGH);
    digitalWrite(extraLed3, HIGH);
    digitalWrite(extraLed4, HIGH);
    digitalWrite(extraLed5, LOW);
  } 
  else if (extraPressCount == 2) {
    digitalWrite(extraLed1, HIGH);
    digitalWrite(extraLed2, HIGH);
    digitalWrite(extraLed3, HIGH);
    digitalWrite(extraLed4, HIGH);
    digitalWrite(extraLed5, HIGH);
  }
}

void celebrateCorrectAnswer() {
  // System 1 LEDs ON
  digitalWrite(ledPin1, HIGH);
  digitalWrite(ledPin2, HIGH);
  digitalWrite(ledPin3, HIGH);
  digitalWrite(ledPin4, HIGH);

  // System 2 LEDs ON except pin 35
  digitalWrite(extraLed1, HIGH);
  digitalWrite(extraLed2, HIGH);
  digitalWrite(extraLed3, HIGH);
  digitalWrite(extraLed4, HIGH);
  digitalWrite(extraLed5, LOW);

  // buzzer ON
  digitalWrite(buzzerPin, HIGH);

  delay(1000);

  // buzzer OFF
  digitalWrite(buzzerPin, LOW);

  resetAllSystems();
}

void celebrateWrongAnswer() {
  // System 2 LEDs ON
  digitalWrite(extraLed1, HIGH);
  digitalWrite(extraLed2, HIGH);
  digitalWrite(extraLed3, HIGH);
  digitalWrite(extraLed4, HIGH);
  digitalWrite(extraLed5, HIGH);

  delay(1000);

  // turn OFF extra LEDs
  resetExtraSystem();

  // 🔴 IMPORTANT: reset System 1 so others can answer immediately
  resetSystem1();
}

void handleSystem2OnePress() {
  // Tell website: correct answer / add point / next question
  Serial.println("SYSTEM2:ONE_PRESS");

  // Arduino effect for correct answer
  celebrateCorrectAnswer();
}

void handleSystem2TwoPress() {
  // Tell website: wrong answer
  Serial.println("SYSTEM2:TWO_PRESS");

  // Arduino effect for wrong answer
  celebrateWrongAnswer();
}

void forceSystem1FinalStage() {
  finalStageActive = true;
  finalStageStartTime = millis();
  firstBuzzActive = false;

  digitalWrite(buzzerPin, HIGH);
  digitalWrite(ledPin1, HIGH);
  digitalWrite(ledPin2, HIGH);
  digitalWrite(ledPin3, HIGH);
  digitalWrite(ledPin4, HIGH);
}

void handleSerialCommands() {
  if (!Serial.available()) return;

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();

  if (cmd == "RESET") {
    resetAllSystems();
  }
  else if (cmd == "CELEBRATE") {
    celebrateCorrectAnswer();
  }
  else if (cmd == "WRONG_EFFECT") {
    celebrateWrongAnswer();
  }
}

void setup() {
  pinMode(buttonPin1, INPUT_PULLUP);
  pinMode(ledPin1, OUTPUT);

  pinMode(buttonPin2, INPUT_PULLUP);
  pinMode(ledPin2, OUTPUT);

  pinMode(buttonPin3, INPUT_PULLUP);
  pinMode(ledPin3, OUTPUT);

  pinMode(buttonPin4, INPUT_PULLUP);
  pinMode(ledPin4, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  pinMode(modeButtonPin, INPUT_PULLUP);
  pinMode(extraLed1, OUTPUT);
  pinMode(extraLed2, OUTPUT);
  pinMode(extraLed3, OUTPUT);
  pinMode(extraLed4, OUTPUT);
  pinMode(extraLed5, OUTPUT);

  Serial.begin(9600);

  resetAllSystems();
}

void loop() {
  handleSerialCommands();

  // -------------------------
  // System 1
  // -------------------------
  bool pressed1 = buttonPressed(buttonPin1, lastReading1, lastDebounceTime1);
  bool pressed2 = buttonPressed(buttonPin2, lastReading2, lastDebounceTime2);
  bool pressed3 = buttonPressed(buttonPin3, lastReading3, lastDebounceTime3);
  bool pressed4 = buttonPressed(buttonPin4, lastReading4, lastDebounceTime4);

  if (winner == 0) {
    if (pressed1) winner = 1;
    else if (pressed2) winner = 2;
    else if (pressed3) winner = 3;
    else if (pressed4) winner = 4;

    if (winner != 0) {
      winnerStartTime = millis();
      firstBuzzStartTime = millis();
      firstBuzzActive = true;
      digitalWrite(buzzerPin, HIGH);
    }
  }

  if (winner != 0 && lastSentWinner == 0) {
    Serial.print("BTN:");
    Serial.println(winner);
    Serial.println("LOCKED");
    lastSentWinner = winner;
  }

  if (winner != 0 && !finalStageActive) {
    digitalWrite(ledPin1, winner == 1 ? HIGH : LOW);
    digitalWrite(ledPin2, winner == 2 ? HIGH : LOW);
    digitalWrite(ledPin3, winner == 3 ? HIGH : LOW);
    digitalWrite(ledPin4, winner == 4 ? HIGH : LOW);

    if (firstBuzzActive && (millis() - firstBuzzStartTime >= buzzerDuration)) {
      digitalWrite(buzzerPin, LOW);
      firstBuzzActive = false;
    }

    if (millis() - winnerStartTime >= lightDuration) {
      Serial.println("TIMEOUT");
      forceSystem1FinalStage();
   }
  }

  if (finalStageActive) {
    digitalWrite(ledPin1, HIGH);
    digitalWrite(ledPin2, HIGH);
    digitalWrite(ledPin3, HIGH);
    digitalWrite(ledPin4, HIGH);

    if (millis() - finalStageStartTime >= buzzerDuration) {
      resetAllSystems();
    }
  }

  // -------------------------
  // System 2
  // -------------------------
  bool modeButtonState = digitalRead(modeButtonPin);

  if (lastModeButtonState == HIGH && modeButtonState == LOW && !extraLedsActive) {
    if (extraPressCount == 0) {
      extraPressCount = 1;
      firstPressTime = millis();
      waitingSecondPress = true;
    } 
    else if (extraPressCount == 1) {
      extraPressCount = 2;
      waitingSecondPress = false;
      handleSystem2TwoPress();
    }

    delay(50);
  }

  lastModeButtonState = modeButtonState;

  if (waitingSecondPress && (millis() - firstPressTime > multiPressDelay)) {
    waitingSecondPress = false;
    handleSystem2OnePress();
  }

  if (extraLedsActive && (millis() - extraLedStartTime >= extraLedDuration)) {
    resetExtraSystem();
  }
}