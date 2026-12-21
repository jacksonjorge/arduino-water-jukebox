
/*
  The Christmas Time Bank
  Arduino Mega 2560
  EE210 Final Project

  10 Christmas LEDs
  1 Red STOP LED
  3 Song Indicator LEDs
  2 Push Buttons
  2 Potentiometers
  1 Passive Music Buzzer
  1 Active Warning Buzzer
  1 LCD1602
  1 Water Level Sensor
*/

#include <Arduino.h>
#include <LiquidCrystal.h>
#include <stdio.h>
#include <string.h>

// 1. Pin Assignments

const uint8_t WATER_PIN = A0;
const uint8_t VOLUME_POT = A2;

const uint8_t BUTTON_A = 22;
const uint8_t BUTTON_B = 23;

const uint8_t MUSIC_PIN = 11;
const uint8_t ALARM_PIN = 30;

const uint8_t STOP_LED = 24;

const uint8_t LED_PINS[] = {
  32, 33, 34, 35, 36,
  37, 38, 39, 40, 41
};

const uint8_t SONG_LED_PINS[] = {
  42, 43, 44
};

const bool ALARM_IS_ACTIVE = true;

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(25, 26, 27, 28, 29, 31);

// 2. System Settings

const uint16_t WATER_THRESHOLDS[] = {
  100, 350, 600
};

const uint16_t WATER_HYSTERESIS = 15;

const uint32_t MAX_CREDIT_MS = 99999000UL;
const uint32_t WARNING_MS = 5000UL;
const uint16_t DEBOUNCE_MS = 30;
const uint16_t SENSOR_INTERVAL = 25;
const uint16_t POT_INTERVAL = 40;
const uint16_t LCD_INTERVAL = 100;
const uint16_t SERIAL_INTERVAL = 500;
const uint16_t FLASH_INTERVAL = 250;

// 3. Musical Notes

struct Note {
  uint16_t hz;
  uint16_t ms;
};

// NOTE_ prefix prevents naming conflicts
// with Arduino analog pin names.

const uint16_t NOTE_C4 = 262;
const uint16_t NOTE_D4 = 294;
const uint16_t NOTE_E4 = 330;
const uint16_t NOTE_F4 = 349;
const uint16_t NOTE_G4 = 392;
const uint16_t NOTE_A4 = 440;
const uint16_t NOTE_B4 = 494;

const uint16_t NOTE_C5 = 523;
const uint16_t NOTE_D5 = 587;
const uint16_t NOTE_E5 = 659;
const uint16_t NOTE_F5 = 698;
const uint16_t NOTE_G5 = 784;
const uint16_t NOTE_A5 = 880;

// 4. SONG 1: JINGLE BELLS

const Note jingle[] = {
  {NOTE_E4,240},{NOTE_E4,240},{NOTE_E4,480},
  {NOTE_E4,240},{NOTE_E4,240},{NOTE_E4,480},
  {NOTE_E4,240},{NOTE_G4,240},{NOTE_C4,360},
  {NOTE_D4,120},{NOTE_E4,720},

  {NOTE_F4,240},{NOTE_F4,240},{NOTE_F4,360},
  {NOTE_F4,120},{NOTE_F4,240},{NOTE_E4,240},
  {NOTE_E4,240},{NOTE_E4,120},{NOTE_E4,120},

  {NOTE_E4,240},{NOTE_D4,240},{NOTE_D4,240},
  {NOTE_E4,240},{NOTE_D4,480},{NOTE_G4,480},

  {NOTE_E4,240},{NOTE_E4,240},{NOTE_E4,480},
  {NOTE_E4,240},{NOTE_E4,240},{NOTE_E4,480},
  {NOTE_E4,240},{NOTE_G4,240},{NOTE_C4,360},
  {NOTE_D4,120},{NOTE_E4,720},

  {NOTE_F4,240},{NOTE_F4,240},{NOTE_F4,360},
  {NOTE_F4,120},{NOTE_F4,240},{NOTE_E4,240},
  {NOTE_E4,240},{NOTE_E4,120},{NOTE_E4,120},

  {NOTE_G4,240},{NOTE_G4,240},{NOTE_F4,240},
  {NOTE_D4,240},{NOTE_C4,960},{0,240}
};

// 5. SONG 2: WE WISH YOU A MERRY CHRISTMAS

const Note wish[] = {
  {NOTE_G4,220},{NOTE_C5,220},{NOTE_C5,110},
  {NOTE_D5,110},{NOTE_C5,110},{NOTE_B4,110},
  {NOTE_A4,440},

  {NOTE_A4,220},{NOTE_D5,220},{NOTE_D5,110},
  {NOTE_E5,110},{NOTE_D5,110},{NOTE_C5,110},
  {NOTE_B4,440},

  {NOTE_G4,220},{NOTE_E5,220},{NOTE_E5,110},
  {NOTE_F5,110},{NOTE_E5,110},{NOTE_D5,110},
  {NOTE_C5,440},

  {NOTE_A4,220},{NOTE_G4,110},{NOTE_G4,110},
  {NOTE_A4,220},{NOTE_D5,220},{NOTE_B4,220},
  {NOTE_C5,660},

  {NOTE_G4,220},{NOTE_C5,220},{NOTE_C5,220},
  {NOTE_C5,220},{NOTE_B4,440},{NOTE_B4,220},

  {NOTE_C5,220},{NOTE_B4,220},{NOTE_A4,220},
  {NOTE_G4,440},{NOTE_D5,220},{NOTE_E5,220},
  {NOTE_D5,220},

  {NOTE_C5,220},{NOTE_G5,220},{NOTE_G4,220},
  {NOTE_G4,110},{NOTE_G4,110},{NOTE_A4,220},
  {NOTE_D5,220},{NOTE_B4,220},{NOTE_C5,660},
  {0,220}
};

// 6. SONG 3: DECK THE HALLS

const Note deck[] = {
  {NOTE_G5,330},{NOTE_F5,110},{NOTE_E5,220},
  {NOTE_D5,220},{NOTE_C5,220},{NOTE_D5,220},
  {NOTE_E5,220},{NOTE_C5,220},

  {NOTE_D5,110},{NOTE_E5,110},{NOTE_F5,110},
  {NOTE_D5,110},{NOTE_E5,330},{NOTE_D5,110},
  {NOTE_C5,220},{NOTE_B4,220},{NOTE_C5,440},

  {NOTE_G5,330},{NOTE_F5,110},{NOTE_E5,220},
  {NOTE_D5,220},{NOTE_C5,220},{NOTE_D5,220},
  {NOTE_E5,220},{NOTE_C5,220},

  {NOTE_D5,110},{NOTE_E5,110},{NOTE_F5,110},
  {NOTE_D5,110},{NOTE_E5,330},{NOTE_D5,110},
  {NOTE_C5,220},{NOTE_B4,220},{NOTE_C5,440},

  {NOTE_D5,330},{NOTE_E5,110},{NOTE_F5,220},
  {NOTE_D5,220},{NOTE_E5,330},{NOTE_F5,110},
  {NOTE_G5,220},{NOTE_D5,220},

  {NOTE_E5,110},{NOTE_F5,110},{NOTE_G5,220},
  {NOTE_A5,110},{NOTE_B4,110},{NOTE_C5,220},
  {NOTE_D5,220},{NOTE_E5,220},{NOTE_F5,220},
  {NOTE_G5,440},

  {NOTE_G5,330},{NOTE_F5,110},{NOTE_E5,220},
  {NOTE_D5,220},{NOTE_C5,220},{NOTE_D5,220},
  {NOTE_E5,220},{NOTE_C5,220},

  {NOTE_A5,110},{NOTE_A5,110},{NOTE_A5,110},
  {NOTE_A5,110},{NOTE_G5,330},{NOTE_F5,110},
  {NOTE_E5,220},{NOTE_D5,220},{NOTE_C5,660},
  {0,220}
};

// 7. Song Database

struct Song {
  const Note *notes;
  uint16_t count;
};

const Song songs[] = {
  {jingle, sizeof(jingle) / sizeof(jingle[0])},
  {wish, sizeof(wish) / sizeof(wish[0])},
  {deck, sizeof(deck) / sizeof(deck[0])}
};

// 8. System Variables

struct Button {
  uint8_t pin;
  bool raw;
  bool stable;
  uint32_t changed;
};

bool buttonPressed(Button &b, uint32_t now);

Button btnA = {BUTTON_A, HIGH, HIGH, 0};
Button btnB = {BUTTON_B, HIGH, HIGH, 0};

uint32_t creditMs = 0;
uint32_t lastLoop = 0;
uint32_t lastSensor = 0;
uint32_t lastPot = 0;
uint32_t lastLCD = 0;
uint32_t lastSerial = 0;

uint32_t warningStart = 0;
uint32_t noteElapsed = 0;

uint16_t waterRaw = 0;
uint16_t noteIndex = 0;
uint16_t volume = 0;

uint16_t currentHz = 0;
uint16_t currentDuty = 0;

uint8_t waterLevel = 0;
uint8_t songIndex = 0;
uint8_t lastBar = 255;

bool playing = false;
bool warningActive = false;
bool alarmOn = false;

char lastLine1[17] = "";
char lastLine2[17] = "";

// 9. Button Debouncing

bool buttonPressed(Button &b, uint32_t now) {

  bool reading = digitalRead(b.pin);

  if (reading != b.raw) {
    b.raw = reading;
    b.changed = now;
  }

  if (b.stable != b.raw &&
      (uint32_t)(now - b.changed) >= DEBOUNCE_MS) {

    b.stable = b.raw;

    return b.stable == LOW;
  }

  return false;
}

// 10. Water Sensor

uint16_t medianWater() {

  uint16_t a = analogRead(WATER_PIN);
  uint16_t b = analogRead(WATER_PIN);
  uint16_t c = analogRead(WATER_PIN);

  if (a > b) {
    uint16_t t = a;
    a = b;
    b = t;
  }

  if (b > c) {
    uint16_t t = b;
    b = c;
    c = t;
  }

  if (a > b) {
    uint16_t t = a;
    a = b;
    b = t;
  }

  return b;
}

void readWater() {

  waterRaw = medianWater();

  while (waterLevel < 3 &&
         waterRaw >=
         WATER_THRESHOLDS[waterLevel] +
         WATER_HYSTERESIS) {

    waterLevel++;
  }

  while (waterLevel > 0 &&
         waterRaw <=
         WATER_THRESHOLDS[waterLevel - 1] -
         WATER_HYSTERESIS) {

    waterLevel--;
  }
}

// 11. MUSIC OUTPUT AND PWM VOLUME Music Output and PWM Volume


void musicOutput(uint16_t hz, uint16_t level) {

  if (hz == 0 || level <= 5) {

    if (currentHz != 0) {
      TCCR1A = 0;
      TCCR1B = 0;
      digitalWrite(MUSIC_PIN, LOW);
    }

    currentHz = 0;
    currentDuty = 0;

    return;
  }

  uint16_t top =
    (uint16_t)(F_CPU / (8UL * hz) - 1UL);

  uint16_t duty =
    (uint16_t)(((uint32_t)(top + 1) * level)
    / 2046UL);

  if (duty == 0) {
    duty = 1;
  }

  if (hz != currentHz) {

    TCCR1B = 0;
    TCCR1A = 0;

    digitalWrite(MUSIC_PIN, LOW);

    TCNT1 = 0;

    ICR1 = top;
    OCR1A = duty;

    TCCR1A = _BV(COM1A1) | _BV(WGM11);

    TCCR1B = _BV(WGM13) |
             _BV(WGM12) |
             _BV(CS11);

  } else if (duty != currentDuty) {

    OCR1A = duty;
  }

  currentHz = hz;
  currentDuty = duty;
}

// 12. Christmas LED Bar

void setBar(uint8_t count) {

  if (count == lastBar) {
    return;
  }

  for (uint8_t i = 0; i < 10; i++) {

    digitalWrite(
      LED_PINS[i],
      i < count ? HIGH : LOW
    );
  }

  lastBar = count;
}

// 13. Stop and song indicator LEDs

void updateIndicators() {

  // Center red LED is ON when stopped.

  digitalWrite(
    STOP_LED,
    playing ? LOW : HIGH
  );

  // Only the selected song LED is ON.

  for (uint8_t i = 0; i < 3; i++) {

    digitalWrite(
      SONG_LED_PINS[i],
      playing && songIndex == i
      ? HIGH : LOW
    );
  }
}

// 14. Music Playback

void updateMusic() {

  if (!playing) {

    musicOutput(0, 0);
    setBar(0);

    return;
  }

  const Note &n =
    songs[songIndex].notes[noteIndex];

  // Sound for 85% of each note.
  // Remaining 15% separates the notes.

  uint16_t hz =
    (noteElapsed <
    ((uint32_t)n.ms * 85UL) / 100UL)
    ? n.hz : 0;

  musicOutput(hz*2, volume);

  if (!hz) {

    setBar(0);
    return;
  }

  uint16_t clipped = constrain(hz, 262, 880);

  uint8_t count =
    1 + (uint32_t)(clipped - 262) * 9 / 618;

  setBar(count);
}

void advanceMusic(uint32_t dt) {

  noteElapsed += dt;

  while (
    noteElapsed >=
    songs[songIndex].notes[noteIndex].ms
  ) {

    noteElapsed -=
      songs[songIndex].notes[noteIndex].ms;

    noteIndex =
      (noteIndex + 1) %
      songs[songIndex].count;
  }
}

void resetNote() {

  noteIndex = 0;
  noteElapsed = 0;
}

void stopMusic() {

  playing = false;
  songIndex = 0;

  resetNote();

  musicOutput(0, 0);
  setBar(0);
  updateIndicators();
}

// 15. Time bank

void updateCredit(uint32_t dt) {

  int8_t rate =
    (int8_t)waterLevel -
    (playing ? 1 : 0);

  if (rate > 0) {

    uint64_t next =
      (uint64_t)creditMs +
      (uint64_t)dt * rate;

    creditMs =
      next > MAX_CREDIT_MS
      ? MAX_CREDIT_MS
      : (uint32_t)next;

  } else if (rate < 0) {

    creditMs =
      dt >= creditMs
      ? 0
      : creditMs - dt;
  }

  if (playing && creditMs == 0) {

    stopMusic();
  }
}

// 16. WARNING BUZZER

void setAlarm(bool on) {

  if (on == alarmOn) {
    return;
  }

  alarmOn = on;

  // Alarm operates independently of STOP LED.

  if (ALARM_IS_ACTIVE) {

    digitalWrite(
      ALARM_PIN,
      on ? HIGH : LOW
    );

  } else {

    if (on) {
      tone(ALARM_PIN, 2000);
    } else {
      noTone(ALARM_PIN);
    }
  }
}

void updateWarning(uint32_t now) {

  bool required =
    playing &&
    creditMs > 0 &&
    creditMs <= WARNING_MS &&
    waterLevel == 0;

  if (!required) {

    warningActive = false;
    setAlarm(false);

    return;
  }

  if (!warningActive) {

    warningActive = true;
    warningStart = now;
  }

  setAlarm(
    ((uint32_t)(now - warningStart)
    / FLASH_INTERVAL) % 2 == 0
  );
}

// 17. LCD Display

void printLine(
  uint8_t row,
  const char *s,
  char *previous
) {

  char padded[17];

  snprintf(
    padded,
    sizeof(padded),
    "%-16.16s",
    s
  );

  if (strcmp(previous, padded) != 0) {

    lcd.setCursor(0, row);
    lcd.print(padded);

    strcpy(previous, padded);
  }
}

void updateLCD() {

  char l1[24];
  char l2[24];

  if (creditMs == 0) {

    printLine(
      0,
      "PLEASE SUBMERGE",
      lastLine1
    );

    printLine(
      1,
      "IN WATER",
      lastLine2
    );

    return;
  }

  unsigned long seconds =
    (creditMs + 999UL) / 1000UL;

  snprintf(
    l1,
    sizeof(l1),
    "TIME: %5lu SEC",
    seconds
  );

  if (playing) {

    snprintf(
      l2,
      sizeof(l2),
      "SONG: %u/3 PLAY",
      (unsigned)(songIndex + 1)
    );

  } else {

    snprintf(
      l2,
      sizeof(l2),
      "STATUS: STOP"
    );
  }

  printLine(0, l1, lastLine1);
  printLine(1, l2, lastLine2);
}

// 18. Volume Potentiometer

void readPots() {

  volume = analogRead(VOLUME_POT);
}

// 19. Setup

void setup() {

  Serial.begin(9600);

  pinMode(BUTTON_A, INPUT_PULLUP);
  pinMode(BUTTON_B, INPUT_PULLUP);

  pinMode(MUSIC_PIN, OUTPUT);
  digitalWrite(MUSIC_PIN, LOW);

  TCCR1A = 0;
  TCCR1B = 0;

  pinMode(ALARM_PIN, OUTPUT);
  digitalWrite(ALARM_PIN, LOW);

  pinMode(STOP_LED, OUTPUT);

  for (uint8_t i = 0; i < 10; i++) {

    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  for (uint8_t i = 0; i < 3; i++) {

    pinMode(SONG_LED_PINS[i], OUTPUT);
    digitalWrite(SONG_LED_PINS[i], LOW);
  }

  lcd.begin(16, 2);

  playing = false;

  setBar(0);
  updateIndicators();

  readWater();
  readPots();
  updateLCD();

  lastLoop = millis();
  lastSensor = lastLoop;
  lastPot = lastLoop;
  lastLCD = lastLoop;
  lastSerial = lastLoop;
}

// 20. Main Loop

void loop() {

  uint32_t now = millis();

  uint32_t dt = now - lastLoop;
  lastLoop = now;

  // Advance music timing.

  if (playing) {
    advanceMusic(dt);
  }

  // Update stored playback time.

  updateCredit(dt);

  // Read water sensor every 25 ms.

  if (now - lastSensor >= SENSOR_INTERVAL) {

    lastSensor = now;
    readWater();
  }

  // Read the push buttons.

  bool a = buttonPressed(btnA, now);
  bool b = buttonPressed(btnB, now);

  // Button B has priority.

  if (b) {

    stopMusic();

  } else if (a && creditMs > 0) {

    if (playing) {

      songIndex = (songIndex + 1) % 3;

    } else {

      songIndex = 0;
      playing = true;
    }

    resetNote();
  }

  // Update music volume.

  if (now - lastPot >= POT_INTERVAL) {

    lastPot = now;
    readPots();
  }

  // Update music, alarm and indicators.

  updateMusic();
  updateWarning(now);
  updateIndicators();

  // Update LCD every 100 ms.

  if (now - lastLCD >= LCD_INTERVAL) {

    lastLCD = now;
    updateLCD();
  }

  // Serial Monitor information for debugging purposes 

  if (now - lastSerial >= SERIAL_INTERVAL) {

    lastSerial = now;

    Serial.print(F("Water ADC: "));
    Serial.print(waterRaw);

    Serial.print(F(" | Level: "));
    Serial.print(waterLevel);

    Serial.print(F(" | Credit ms: "));
    Serial.print(creditMs);

    Serial.print(F(" | Song: "));
    Serial.print(songIndex + 1);

    Serial.print(F(" | Volume: "));
    Serial.print(volume);

    Serial.print(F(" | Playing: "));
    Serial.println(playing);
  }
}