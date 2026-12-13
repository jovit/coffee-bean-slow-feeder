/*
  Coffee Bean Slow Feeder - Arduino Nano firmware
  ===============================================

  The latching button is the power switch. Press it in: after a short pause
  the disk starts turning and keeps turning. Press it again: everything is off.

  Wiring (see the build guide):
    ULN2003 IN1, IN2, IN3, IN4  <-  Nano A1, A2, A3, A4
    ULN2003 + and -             <-  5 V and GND from the MT3608 (set to 5.0 V)
    Nano 5V and GND             <-  5 V and GND from the MT3608
    Optional battery check: 100k from MT3608 VIN+ to A0, and 100k from A0 to GND.

  Upload settings in the Arduino IDE:
    Board: "Arduino Nano"   Processor: "ATmega328P"
    (if the upload fails, choose "ATmega328P (Old Bootloader)" instead)
*/

// ------------------------- settings you can change -------------------------

const float    DISK_RPM          = 12.0;  // disk speed; each turn drops 5 notches of beans.
                                          // The 28BYJ-48 is reliable up to about 14 rpm.
const int8_t   DIRECTION         = 1;     // 1 or -1: which way the disk turns
const uint8_t  AUTO_STOP_MINUTES = 10;    // stop and release the motor if left on (0 = never)

const bool     BATTERY_CHECK     = false; // true only if the two 100k resistors are fitted
const float    LOW_BATTERY_V     = 3.30;  // stop below this battery voltage (measured while running)

// Anti-jam: every UNJAM_EVERY_STEPS steps, back up UNJAM_BACK_STEPS steps (0 = off).
// 4076 steps = one turn of the disk.
const uint16_t UNJAM_EVERY_STEPS = 0;
const uint16_t UNJAM_BACK_STEPS  = 100;

// ------------------------- fixed values -------------------------

const uint8_t  COIL_PINS[4]       = {A1, A2, A3, A4};  // ULN2003 IN1..IN4
const float    HALF_STEPS_PER_REV = 4076.0;            // 28BYJ-48: 64 half-steps x 63.68:1 gearbox
const float    MAX_RPM            = 15.0;
const float    START_RPM          = 3.0;
const uint16_t START_DELAY_MS     = 500;    // pause after power-on before the disk moves
const uint16_t RAMP_MS            = 800;    // soft start from START_RPM to DISK_RPM
const float    DIVIDER_RATIO      = 2.0;    // 100k + 100k
const float    ADC_REF_V          = 5.0;    // the Nano runs from the 5.0 V boost output

// Half-step pattern; bit 0 = IN1 ... bit 3 = IN4.
const uint8_t HALF_STEP[8] = {0b0001, 0b0011, 0b0010, 0b0110, 0b0100, 0b1100, 0b1000, 0b1001};

enum State : uint8_t { WAITING, RUNNING, STOPPED_TIMEOUT, STOPPED_LOW_BATTERY };

State         state          = WAITING;
uint8_t       phase          = 0;
unsigned long runStartMs     = 0;
unsigned long lastStepUs     = 0;
uint16_t      stepsSinceUnjam = 0;
float         batteryV       = 4.2;
unsigned long lastBatteryMs  = 0;
unsigned long lowSinceMs     = 0;
unsigned long lastReportMs   = 0;

void writeCoils(uint8_t pattern) {
  for (uint8_t i = 0; i < 4; i++) {
    digitalWrite(COIL_PINS[i], (pattern >> i) & 1);
  }
}

void releaseMotor() {
  writeCoils(0);  // no current through the coils: no heat, no battery drain
}

void stepOnce(int8_t dir) {
  phase = (phase + (dir > 0 ? 1 : 7)) & 7;
  writeCoils(HALF_STEP[phase]);
}

unsigned long stepIntervalUs(float rpm) {
  if (rpm > MAX_RPM) rpm = MAX_RPM;
  if (rpm < 0.5) rpm = 0.5;
  return (unsigned long)(60.0e6 / (rpm * HALF_STEPS_PER_REV));
}

// Blocking moves, used only for the anti-jam back-off and the low-battery signal.
void moveSteps(uint16_t steps, int8_t dir) {
  unsigned long interval = stepIntervalUs(DISK_RPM);
  for (uint16_t i = 0; i < steps; i++) {
    stepOnce(dir);
    delayMicroseconds(interval);
  }
}

float readBatteryVolts() {
  return analogRead(A0) * (ADC_REF_V / 1023.0) * DIVIDER_RATIO;
}

void stopFeeder(State why) {
  if (why == STOPPED_LOW_BATTERY) {
    // Signal "battery low" by rocking the disk back and forth three times.
    for (uint8_t i = 0; i < 3; i++) {
      moveSteps(150, -DIRECTION);
      moveSteps(150, DIRECTION);
      delay(150);
    }
  }
  releaseMotor();
  state = why;
  Serial.println(why == STOPPED_LOW_BATTERY ? F("Stopped: battery low, please charge")
                                            : F("Stopped: auto-stop time reached"));
}

void setup() {
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(COIL_PINS[i], OUTPUT);
  }
  releaseMotor();
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("Coffee Bean Slow Feeder ready"));
  if (BATTERY_CHECK) {
    batteryV = readBatteryVolts();
  }
}

void loop() {
  unsigned long nowMs = millis();

  switch (state) {
    case WAITING:
      if (nowMs >= START_DELAY_MS) {
        state = RUNNING;
        runStartMs = nowMs;
        lastStepUs = micros();
        digitalWrite(LED_BUILTIN, HIGH);
      }
      break;

    case RUNNING: {
      unsigned long runMs = nowMs - runStartMs;

      float rpm = DISK_RPM;
      if (runMs < RAMP_MS) {
        rpm = START_RPM + (DISK_RPM - START_RPM) * (float)runMs / RAMP_MS;
      }
      unsigned long interval = stepIntervalUs(rpm);
      unsigned long nowUs = micros();
      if (nowUs - lastStepUs >= interval) {
        lastStepUs += interval;
        if (nowUs - lastStepUs >= interval) lastStepUs = nowUs;  // fell behind: resync
        stepOnce(DIRECTION);

        if (UNJAM_EVERY_STEPS > 0 && ++stepsSinceUnjam == UNJAM_EVERY_STEPS) {
          stepsSinceUnjam = 0;
          moveSteps(UNJAM_BACK_STEPS, -DIRECTION);
          moveSteps(UNJAM_BACK_STEPS, DIRECTION);
          lastStepUs = micros();
        }
      }

      if (AUTO_STOP_MINUTES > 0 && runMs >= AUTO_STOP_MINUTES * 60000UL) {
        stopFeeder(STOPPED_TIMEOUT);
        break;
      }

      if (BATTERY_CHECK && nowMs - lastBatteryMs >= 100) {
        lastBatteryMs = nowMs;
        batteryV += (readBatteryVolts() - batteryV) * 0.1;  // smooth out motor ripple
        if (runMs > 2000 && batteryV < LOW_BATTERY_V) {
          if (lowSinceMs == 0) lowSinceMs = nowMs;
          if (nowMs - lowSinceMs >= 3000) {
            stopFeeder(STOPPED_LOW_BATTERY);
            break;
          }
        } else {
          lowSinceMs = 0;
        }
      }

      if (nowMs - lastReportMs >= 2000) {
        lastReportMs = nowMs;
        Serial.print(F("running "));
        Serial.print(runMs / 1000);
        Serial.print(F(" s"));
        if (BATTERY_CHECK) {
          Serial.print(F(", battery "));
          Serial.print(batteryV, 2);
          Serial.print(F(" V"));
        }
        Serial.println();
      }
      break;
    }

    case STOPPED_TIMEOUT:
    case STOPPED_LOW_BATTERY: {
      // The Nano's own "L" LED blinks: slow = auto-stop, fast = battery low.
      unsigned long period = (state == STOPPED_TIMEOUT) ? 1000 : 250;
      digitalWrite(LED_BUILTIN, (nowMs / period) % 2);
      break;
    }
  }
}
