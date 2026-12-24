/*
  Coffee Bean Slow Feeder - Arduino Nano firmware
  ===============================================

  The latching button is the power switch. Press it in: after a short pause
  the disk starts turning and keeps turning. Press it again: everything is off.

  Quiet motor: instead of switching the motor's coils hard on and off, the code
  fades the current smoothly from one coil to the next.

  Wiring (see the build guide):
    ULN2003 IN1, IN2, IN3, IN4  <-  Nano A1, A2, A3, A4  (must be these four pins)
    ULN2003 + and -             <-  5 V and GND from the MT3608 (set to 5.0 V)
    Nano 5V and GND             <-  5 V and GND from the MT3608
    Optional battery check: 100k from MT3608 VIN+ to A0, and 100k from A0 to GND.

  Upload settings in the Arduino IDE:
    Board: "Arduino Nano"   Processor: "ATmega328P"
    (if the upload fails, choose "ATmega328P (Old Bootloader)" instead)
*/

// ------------------------- settings you can change -------------------------

const float    DISK_RPM          = 12.0;  // disk speed; each turn drops 5 notches of beans.
                                          // Slower is quieter. The 28BYJ-48 is reliable up to about 14 rpm.
const int8_t   DIRECTION         = 1;     // 1 or -1: which way the disk turns
const uint8_t  AUTO_STOP_MINUTES = 10;    // stop and release the motor if left on (0 = never)
const float    MOTOR_BOOST       = 0.0;   // 0 = quietest; up to 0.5 = stronger, but louder

const bool     BATTERY_CHECK     = false; // true only if the two 100k resistors are fitted
const float    LOW_BATTERY_V     = 3.30;  // stop below this battery voltage (measured while running)

// Anti-jam: every UNJAM_EVERY_STEPS steps, back up UNJAM_BACK_STEPS steps (0 = off).
// 4076 steps = one turn of the disk.
const uint16_t UNJAM_EVERY_STEPS = 0;
const uint16_t UNJAM_BACK_STEPS  = 100;

// ------------------------- fixed values -------------------------

const float    STEPS_PER_REV  = 4076.0;   // 28BYJ-48: 64 half-steps x 63.68:1 gearbox
const float    MAX_RPM        = 15.0;
const float    START_RPM      = 3.0;
const uint16_t START_DELAY_MS = 500;      // pause after power-on before the disk moves
const uint16_t RAMP_MS        = 800;      // soft start from START_RPM to DISK_RPM
const float    DIVIDER_RATIO  = 2.0;      // 100k + 100k
const float    ADC_REF_V      = 5.0;      // the Nano runs from the 5.0 V boost output

// Coils on port C (A1 = PC1 ... A4 = PC4). IN1/IN3 and IN2/IN4 are the two halves of one winding each.
const uint8_t  IN1 = _BV(PC1), IN2 = _BV(PC2), IN3 = _BV(PC3), IN4 = _BV(PC4);
const uint8_t  ALL_COILS = IN1 | IN2 | IN3 | IN4;

const uint16_t PWM_HZ     = 25000;        // too high to hear
const int16_t  PWM_COUNTS = F_CPU / PWM_HZ;    // clock ticks per period
const int16_t  LATENCY    = 15;           // switching on takes this many ticks longer than switching off
const int16_t  SHORTEST   = 60, LONGEST = PWM_COUNTS - 45;

// Motor and driver data, used to work out how long each coil must be on.
const float SUPPLY_V = 5.0, SWITCH_DROP = 0.85, DIODE_DROP = 0.80;   // ULN2003 transistor and diode
const float COIL_OHM = 50.0, COIL_HENRY = 0.025, FULL_CURRENT = 0.083, CLAMPING = 0.8;

enum State : uint8_t { WAITING, RUNNING, STOPPED_TIMEOUT, STOPPED_LOW_BATTERY };

State         state         = WAITING;
unsigned long runStartMs    = 0;
unsigned long lastUnjamMs   = 0;
float         batteryV      = 4.2;
unsigned long lastBatteryMs = 0;
unsigned long lowSinceMs    = 0;
unsigned long lastReportMs  = 0;

// ------------------------- quiet motor drive -------------------------
// 25000 times a second the timer switches one half of each winding on, and off again after the time from
// the table. The table holds half an electrical turn (128 of 256 positions) of a sine-shaped current,
// corrected for the coil's inductance and the driver's diodes. + = first half of the winding, - = second half.

int16_t           coilTime[128];
volatile bool     driving  = false;
volatile bool     reversed = false;
volatile uint32_t phase    = 0;           // electrical angle, 2^32 = one electrical turn = 8 half-steps
volatile uint32_t phaseAdd = 0;           // added every 1/25000 s
volatile uint32_t msCount  = 0;
uint8_t           nextOn = 0, nextOff1 = 0xFF, nextOff2 = 0xFF;
volatile uint8_t  off1 = 0xFF, off2 = 0xFF;

ISR(TIMER1_OVF_vect) {                    // start of a PWM period
  PORTC = (PORTC & ~ALL_COILS) | nextOn;
  off1 = nextOff1;
  off2 = nextOff2;
  sei();                                  // the two switch-off interrupts below may cut in from here on

  static uint8_t part = 0;
  if (++part == PWM_HZ / 1000) { part = 0; msCount++; }

  uint8_t on = 0;
  if (driving) {
    uint32_t p = phase + phaseAdd;
    phase = p;
    uint8_t i = p >> 24;

    uint8_t j = i + 64;                   // winding 1: cosine
    int16_t t = coilTime[j & 127];
    if (j & 128) t = -t;
    if (t >= 0) { nextOff1 = (uint8_t)~IN1; if (t) on |= IN1; }
    else        { nextOff1 = (uint8_t)~IN3; on |= IN3; t = -t; }
    if (t == PWM_COUNTS) { nextOff1 = 0xFF; t = 0; }     // stays on: nothing to switch off
    OCR1A = t ? t + LATENCY : PWM_COUNTS / 2;

    t = coilTime[i & 127];                // winding 2: sine (the other way round when reversed)
    if (((i & 128) != 0) != reversed) t = -t;
    if (t >= 0) { nextOff2 = (uint8_t)~IN2; if (t) on |= IN2; }
    else        { nextOff2 = (uint8_t)~IN4; on |= IN4; t = -t; }
    if (t == PWM_COUNTS) { nextOff2 = 0xFF; t = 0; }
    OCR1B = t ? t + LATENCY : PWM_COUNTS / 2;
  }
  nextOn = on;                            // the timer takes over the new times at the start of the next period too
}

ISR(TIMER1_COMPA_vect) { PORTC &= off1; }
ISR(TIMER1_COMPB_vect) { PORTC &= off2; }

// Share of each PWM period a half winding must be on to carry `amps` while its voltage has to average `volts`.
float onShare(float amps, float volts) {
  float on = SUPPLY_V - SWITCH_DROP - amps * COIL_OHM;
  if (on > DIODE_DROP) on -= CLAMPING * (on - DIODE_DROP) / 2;       // the other half winding holds it back
  float off = (amps > 0.0001) ? -(DIODE_DROP + amps * COIL_OHM) : 0;
  return (volts - off) / (on - off);
}

void buildCoilTimes() {
  float radPerSec = 2 * PI * constrain(DISK_RPM, 0.5, MAX_RPM) / 60 * STEPS_PER_REV / 8;
  for (uint8_t i = 0; i < 128; i++) {
    float s = sin(i * PI / 128), c = cos(i * PI / 128);
    float amps  = FULL_CURRENT * (s + MOTOR_BOOST * (s - s * s * s));
    float volts = FULL_CURRENT * c * (1 + MOTOR_BOOST * (1 - 3 * s * s)) * radPerSec * COIL_HENRY;
    float share = onShare(amps, volts);
    if (share < 0) share = (amps < 0.005) ? -max(0.0, onShare(-amps, -volts)) : 0;
    int16_t t = lround(fabs(share) * PWM_COUNTS);
    if (t < SHORTEST) t = 0;                                  // too short to switch cleanly
    if (t > LONGEST)  t = PWM_COUNTS;                         // = stays on
    coilTime[i] = (share < 0) ? -t : t;
  }
}

void startTimer() {
  DDRC |= ALL_COILS;
  TIMSK0 = 0;                             // stop the Arduino clock (millis, delay): it would make the motor tick
  TCCR1A = _BV(WGM11);                    // fast PWM, counts up to ICR1
  TCCR1B = _BV(WGM13) | _BV(WGM12) | _BV(CS10);
  ICR1   = PWM_COUNTS - 1;
  OCR1A  = PWM_COUNTS / 2;
  OCR1B  = PWM_COUNTS / 2;
  TIFR1  = 0xFF;
  TIMSK1 = _BV(TOIE1) | _BV(OCIE1A) | _BV(OCIE1B);
}

unsigned long nowMs() {                   // read twice instead of blocking interrupts: keeps the motor smooth
  unsigned long a, b;
  do { a = msCount; b = msCount; } while (a != b);
  return a;
}

void waitMs(unsigned long ms) {
  unsigned long t0 = nowMs();
  while (nowMs() - t0 < ms) {}
}

void turn(float rpm, int8_t dir) {
  static float lastRpm = 0;
  rpm = constrain(rpm, 0.5, MAX_RPM);
  if (driving && rpm == lastRpm && reversed == (dir < 0)) return;
  lastRpm = rpm;
  uint32_t add = rpm / 60 * STEPS_PER_REV / 8 / PWM_HZ * 4294967296.0;
  uint8_t old = SREG; cli();
  if (reversed != (dir < 0)) {            // mirror the angle, so the rotor doesn't jump
    reversed = (dir < 0);
    phase = -phase;
  }
  phaseAdd = add;
  driving = true;
  SREG = old;
}

void releaseMotor() {
  driving = false;                        // no current through the coils: no heat, no battery drain
}

// Turns a number of half-steps at normal speed and waits for it.
void moveSteps(uint16_t steps, int8_t dir) {
  turn(DISK_RPM, dir);
  waitMs(steps * 60000.0 / (DISK_RPM * STEPS_PER_REV));
}

// ------------------------- messages (115200 baud) -------------------------
// Sent without interrupts, so they can't be heard in the motor.

void say(char c) { while (!(UCSR0A & _BV(UDRE0))) {} UDR0 = c; }
void say(const __FlashStringHelper *text) {
  const char *p = reinterpret_cast<const char *>(text);
  while (char c = pgm_read_byte(p++)) say(c);
}
void say(float value, uint8_t decimals) {
  char text[12];
  dtostrf(value, 1, decimals, text);
  for (char *p = text; *p; p++) say(*p);
}

void startMessages() {
  UCSR0A = _BV(U2X0);
  UBRR0  = 16;
  UCSR0B = _BV(TXEN0);
}

// ------------------------- main program -------------------------

float readBatteryVolts() {
  return analogRead(A0) * (ADC_REF_V / 1023.0) * DIVIDER_RATIO;
}

void stopFeeder(State why) {
  if (why == STOPPED_LOW_BATTERY) {
    // Signal "battery low" by rocking the disk back and forth three times.
    for (uint8_t i = 0; i < 3; i++) {
      moveSteps(150, -DIRECTION);
      moveSteps(150, DIRECTION);
      releaseMotor();
      waitMs(150);
    }
  }
  releaseMotor();
  state = why;
  say(why == STOPPED_LOW_BATTERY ? F("Stopped: battery low, please charge\r\n")
                                 : F("Stopped: auto-stop time reached\r\n"));
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  startMessages();
  buildCoilTimes();
  startTimer();
  say(F("Coffee Bean Slow Feeder ready (quiet motor)\r\n"));
  if (BATTERY_CHECK) {
    batteryV = readBatteryVolts();
  }
}

void loop() {
  unsigned long now = nowMs();

  switch (state) {
    case WAITING:
      if (now >= START_DELAY_MS) {
        state = RUNNING;
        runStartMs = lastUnjamMs = now;
        turn(START_RPM, DIRECTION);
        digitalWrite(LED_BUILTIN, HIGH);
      }
      break;

    case RUNNING: {
      unsigned long runMs = now - runStartMs;

      if (runMs < RAMP_MS) {
        turn(START_RPM + (DISK_RPM - START_RPM) * (float)runMs / RAMP_MS, DIRECTION);
      } else {
        turn(DISK_RPM, DIRECTION);
      }

      if (UNJAM_EVERY_STEPS > 0 && now - lastUnjamMs >= UNJAM_EVERY_STEPS * 60000.0 / (DISK_RPM * STEPS_PER_REV)) {
        moveSteps(UNJAM_BACK_STEPS, -DIRECTION);
        moveSteps(UNJAM_BACK_STEPS, DIRECTION);
        lastUnjamMs = nowMs();
      }

      if (AUTO_STOP_MINUTES > 0 && runMs >= AUTO_STOP_MINUTES * 60000UL) {
        stopFeeder(STOPPED_TIMEOUT);
        break;
      }

      if (BATTERY_CHECK && now - lastBatteryMs >= 100) {
        lastBatteryMs = now;
        batteryV += (readBatteryVolts() - batteryV) * 0.1;  // smooth out motor ripple
        if (runMs > 2000 && batteryV < LOW_BATTERY_V) {
          if (lowSinceMs == 0) lowSinceMs = now;
          if (now - lowSinceMs >= 3000) {
            stopFeeder(STOPPED_LOW_BATTERY);
            break;
          }
        } else {
          lowSinceMs = 0;
        }
      }

      if (now - lastReportMs >= 2000) {
        lastReportMs = now;
        say(F("running "));
        say(runMs / 1000, 0);
        say(F(" s"));
        if (BATTERY_CHECK) {
          say(F(", battery "));
          say(batteryV, 2);
          say(F(" V"));
        }
        say(F("\r\n"));
      }
      break;
    }

    case STOPPED_TIMEOUT:
    case STOPPED_LOW_BATTERY: {
      // The Nano's own "L" LED blinks: slow = auto-stop, fast = battery low.
      unsigned long period = (state == STOPPED_TIMEOUT) ? 1000 : 250;
      digitalWrite(LED_BUILTIN, (now / period) % 2);
      break;
    }
  }
}
