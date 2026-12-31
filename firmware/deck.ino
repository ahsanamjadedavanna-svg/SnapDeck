// Paste this into Wokwi's sketch.ino (same code as deck.ino)
const uint8_t BUTTON_PINS[10] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11}; // D2..D11 to GND
const uint8_t ENC_CLK = A0;
const uint8_t ENC_DT  = A1;
const uint8_t ENC_SW  = A2;

const unsigned long DEBOUNCE_MS = 25;
const unsigned long LONG_PRESS_MS = 1000;

bool btnStable[10];
bool btnLastRead[10];
unsigned long btnLastChange[10];

int lastClkState = HIGH;

bool swStable = HIGH;
bool swLastRead = HIGH;
unsigned long swLastChange = 0;
unsigned long swPressStart = 0;
bool swLongSent = false;

void setup() {
  Serial.begin(9600);

  unsigned long now = millis();
  for (uint8_t i = 0; i < 10; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    bool reading = digitalRead(BUTTON_PINS[i]);
    btnStable[i] = reading;
    btnLastRead[i] = reading;
    btnLastChange[i] = now;
  }

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);

  lastClkState = digitalRead(ENC_CLK);
  swStable = digitalRead(ENC_SW);
  swLastRead = swStable;
  swLastChange = now;
}

void pollButtons(unsigned long now) {
  for (uint8_t i = 0; i < 10; i++) {
    bool reading = digitalRead(BUTTON_PINS[i]);

    if (reading != btnLastRead[i]) {
      btnLastChange[i] = now;
      btnLastRead[i] = reading;
    }

    if ((now - btnLastChange[i]) >= DEBOUNCE_MS && reading != btnStable[i]) {
      btnStable[i] = reading;
      if (btnStable[i] == LOW) {
        Serial.print("BTN_");
        Serial.println(i + 1);
      }
    }
  }
}

void pollEncoder() {
  int clkState = digitalRead(ENC_CLK);
  if (clkState != lastClkState) {
    if (clkState == LOW) {
      int dtState = digitalRead(ENC_DT);
      if (dtState != clkState) {
        Serial.println("KNOB_RIGHT");
      } else {
        Serial.println("KNOB_LEFT");
      }
    }
    lastClkState = clkState;
  }
}

void pollEncoderSwitch(unsigned long now) {
  bool reading = digitalRead(ENC_SW);

  if (reading != swLastRead) {
    swLastChange = now;
    swLastRead = reading;
  }

  if ((now - swLastChange) >= DEBOUNCE_MS && reading != swStable) {
    swStable = reading;

    if (swStable == LOW) {
      swPressStart = now;
      swLongSent = false;
    } else if (!swLongSent) {
      Serial.println("KNOB_SHORT_PRESS");
    }
  }

  if (swStable == LOW && !swLongSent && (now - swPressStart) >= LONG_PRESS_MS) {
    swLongSent = true;
    Serial.println("KNOB_LONG_PRESS");
  }
}

void loop() {
  unsigned long now = millis();
  pollButtons(now);
  pollEncoder();
  pollEncoderSwitch(now);
}

