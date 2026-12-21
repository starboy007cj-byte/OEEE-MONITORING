/*
  ByteForge - ESP32 Retrofit OEE / Machine Status Demonstrator
  Board: ESP32 DevKit V1, ESP-WROOM-32, 30-pin

  Libraries:
    - Adafruit GFX Library
    - Adafruit SSD1306

  Confirmed project pin assignments:
    Proximity sensor interface output: GPIO19
    Green LED: GPIO14
    Yellow LED: GPIO27
    Red LED: GPIO13
    Passive buzzer: GPIO23
    OLED: I2C SDA=GPIO21, SCL=GPIO22, address=0x3C
    Four-button module: GPIO32, GPIO33, GPIO25, GPIO26
      Common button-module GND -> ESP32 GND

  IMPORTANT SENSOR INTERFACE:
    LJ12A3-4-Z/BX is a 12 V NPN, normally-open sensor.
    Never connect its black output directly to an ESP32 GPIO.
    GPIO19 must receive a properly conditioned 3.3 V logic signal from
    a suitable interface circuit. Verify the interface output polarity.

  This sketch is a prototype counter and operator-status demonstrator.
  It does not claim to calculate complete OEE without planned production
  time, ideal cycle time, total count and reject count inputs.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const uint8_t SENSOR_PIN = 19;
const uint8_t GREEN_LED = 14;
const uint8_t YELLOW_LED = 27;
const uint8_t RED_LED = 13;
const uint8_t BUZZER_PIN = 23;

const uint8_t BUTTON_NO_PROBLEM = 32;
const uint8_t BUTTON_BREAKDOWN = 33;
const uint8_t BUTTON_MACHINE_BROKE = 25;
const uint8_t BUTTON_PLANNED_BREAK = 26;

const unsigned long SENSOR_DEBOUNCE_MS = 35;
const unsigned long YELLOW_AFTER_MS = 5000;
const unsigned long RED_AFTER_MS = 10000;
const unsigned long BEEP_ON_MS = 150;
const unsigned long BEEP_OFF_MS = 450;

enum MachineState {
  AUTO_RUNNING,
  LITTLE_BREAKDOWN,
  MACHINE_BROKE_DOWN,
  PLANNED_BREAK
};

MachineState machineState = AUTO_RUNNING;

unsigned long lastPartTime = 0;
unsigned long lastSensorChange = 0;
unsigned long lastBeepChange = 0;
unsigned long lastDisplayUpdate = 0;

bool stableSensorState = HIGH;
bool previousRawSensorState = HIGH;
bool partCountArmed = true;
bool buzzerIsOn = false;
bool manualStateSelected = false;

unsigned long partCount = 0;

void setAllLedsOff() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
}

void stopBuzzer() {
  noTone(BUZZER_PIN);
  buzzerIsOn = false;
}

void showScreen(const char *line1, const char *line2) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(line1);
  display.setCursor(0, 16);
  display.println(line2);
  display.setCursor(0, 42);
  display.print("Parts: ");
  display.println(partCount);
  display.display();
}

void applyMachineState() {
  setAllLedsOff();

  switch (machineState) {
    case AUTO_RUNNING:
      digitalWrite(GREEN_LED, HIGH);
      stopBuzzer();
      showScreen("NO PROBLEM", "Machine running");
      break;

    case LITTLE_BREAKDOWN:
      digitalWrite(YELLOW_LED, HIGH);
      // Intermittent buzzer is handled without blocking in updateBuzzer().
      showScreen("A LITTLE", "BREAKDOWN");
      break;

    case MACHINE_BROKE_DOWN:
      digitalWrite(RED_LED, HIGH);
      tone(BUZZER_PIN, 2000);
      buzzerIsOn = true;
      showScreen("MACHINE BROKE", "DOWN");
      break;

    case PLANNED_BREAK:
      digitalWrite(YELLOW_LED, HIGH);
      stopBuzzer();
      showScreen("PLANNED BREAK", "Machine paused");
      break;
  }
}

void updateBuzzer() {
  if (machineState != LITTLE_BREAKDOWN) {
    if (machineState != MACHINE_BROKE_DOWN) stopBuzzer();
    return;
  }

  unsigned long now = millis();
  unsigned long interval = buzzerIsOn ? BEEP_ON_MS : BEEP_OFF_MS;

  if (now - lastBeepChange >= interval) {
    lastBeepChange = now;
    buzzerIsOn = !buzzerIsOn;

    if (buzzerIsOn) {
      tone(BUZZER_PIN, 1800);
    } else {
      noTone(BUZZER_PIN);
    }
  }
}

bool buttonPressed(uint8_t pin) {
  // Button module is assumed active LOW, using INPUT_PULLUP.
  if (digitalRead(pin) == LOW) {
    delay(25);
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW) delay(5);
      return true;
    }
  }
  return false;
}

void handleButtons() {
  if (buttonPressed(BUTTON_NO_PROBLEM)) {
    machineState = AUTO_RUNNING;
    manualStateSelected = false;
    applyMachineState();
  } else if (buttonPressed(BUTTON_BREAKDOWN)) {
    machineState = LITTLE_BREAKDOWN;
    manualStateSelected = true;
    buzzerIsOn = false;
    lastBeepChange = millis();
    noTone(BUZZER_PIN);
    applyMachineState();
  } else if (buttonPressed(BUTTON_MACHINE_BROKE)) {
    machineState = MACHINE_BROKE_DOWN;
    manualStateSelected = true;
    applyMachineState();
  } else if (buttonPressed(BUTTON_PLANNED_BREAK)) {
    machineState = PLANNED_BREAK;
    manualStateSelected = true;
    applyMachineState();
  }
}

void updatePartCounter() {
  bool raw = digitalRead(SENSOR_PIN);
  unsigned long now = millis();

  if (raw != previousRawSensorState) {
    previousRawSensorState = raw;
    lastSensorChange = now;
  }

  if (now - lastSensorChange >= SENSOR_DEBOUNCE_MS) {
    if (raw != stableSensorState) {
      stableSensorState = raw;

      // Active-LOW pulse from the safe 3.3 V sensor interface.
      if (stableSensorState == LOW && partCountArmed) {
        partCount++;
        partCountArmed = false;
        lastPartTime = now;

        // A new detected part returns automatic mode to running.
        if (!manualStateSelected) {
          machineState = AUTO_RUNNING;
          setAllLedsOff();
          digitalWrite(GREEN_LED, HIGH);
          stopBuzzer();
        }
      }

      // Re-arm after the sensor output returns inactive.
      if (stableSensorState == HIGH) {
        partCountArmed = true;
      }
    }
  }

  // Automatic idle/stall indication only applies in automatic mode.
  if (!manualStateSelected && lastPartTime != 0) {
    unsigned long elapsed = now - lastPartTime;

    if (elapsed >= RED_AFTER_MS) {
      machineState = MACHINE_BROKE_DOWN;
      applyMachineState();
    } else if (elapsed >= YELLOW_AFTER_MS) {
      machineState = LITTLE_BREAKDOWN;
      buzzerIsOn = false;
      lastBeepChange = now;
      noTone(BUZZER_PIN);
      applyMachineState();
    }
  }
}

void refreshCountOnScreen() {
  if (millis() - lastDisplayUpdate < 500) return;
  lastDisplayUpdate = millis();

  // Refresh count while keeping the selected state message.
  const char *line1 = "NO PROBLEM";
  const char *line2 = "Machine running";

  switch (machineState) {
    case AUTO_RUNNING: line1 = "NO PROBLEM"; line2 = "Machine running"; break;
    case LITTLE_BREAKDOWN: line1 = "A LITTLE"; line2 = "BREAKDOWN"; break;
    case MACHINE_BROKE_DOWN: line1 = "MACHINE BROKE"; line2 = "DOWN"; break;
    case PLANNED_BREAK: line1 = "PLANNED BREAK"; line2 = "Machine paused"; break;
  }

  showScreen(line1, line2);
}

void setup() {
  Serial.begin(115200);

  pinMode(SENSOR_PIN, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(BUTTON_NO_PROBLEM, INPUT_PULLUP);
  pinMode(BUTTON_BREAKDOWN, INPUT_PULLUP);
  pinMode(BUTTON_MACHINE_BROKE, INPUT_PULLUP);
  pinMode(BUTTON_PLANNED_BREAK, INPUT_PULLUP);

  setAllLedsOff();
  stopBuzzer();

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("SSD1306 OLED not found. Check wiring/address.");
    while (true) delay(100);
  }

  stableSensorState = digitalRead(SENSOR_PIN);
  previousRawSensorState = stableSensorState;

  lastPartTime = millis();
  machineState = AUTO_RUNNING;
  applyMachineState();

  Serial.println("ByteForge OEE prototype started.");
}

void loop() {
  updatePartCounter();
  handleButtons();
  updateBuzzer();
  refreshCountOnScreen();

  static unsigned long lastSerial = 0;
  if (millis() - lastSerial >= 1000) {
    lastSerial = millis();
    Serial.print("Part count: ");
    Serial.println(partCount);
  }
}
