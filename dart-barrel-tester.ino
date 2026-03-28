#include <FastAccelStepper.h>

// ----- MOTION PARAMETERS -----

const int   MOTOR_STEPS_PER_REV = 200;
const int   MICROSTEPS         = 8;
const float LEAD_SCREW_PITCH   = 5.0;  // mm per revolution
const float STEPS_PER_MM       = (MOTOR_STEPS_PER_REV * MICROSTEPS) / LEAD_SCREW_PITCH;
const float DISTANCE          = 105.0;  // mm
const float FORWARD_SPEED     = 130.0;  // mm/s
const float RETURN_SPEED      = 130.0;  // mm/s
const float ACCEL_DISTANCE    = 25.0;   // mm to reach full speed
const uint32_t FORWARD_ACCEL  = (uint32_t)((FORWARD_SPEED * FORWARD_SPEED) / (2.0 * ACCEL_DISTANCE) * STEPS_PER_MM);
const uint32_t RETURN_ACCEL   = (uint32_t)((RETURN_SPEED  * RETURN_SPEED)  / (2.0 * ACCEL_DISTANCE) * STEPS_PER_MM);
const float    MANUAL_SPEED   = 25.0;   // mm/s
const uint32_t MANUAL_ACCEL   = (uint32_t)(100.0 * STEPS_PER_MM);  // mm/s^2
const int          CYCLES     = 10;
const unsigned long PAUSE_MS  = 1000;

// ----- PINS -----
const uint8_t STEP_PIN = 16;
const uint8_t DIR_PIN  = 17;

// ----- GLOBALS -----
FastAccelStepperEngine engine = FastAccelStepperEngine();
FastAccelStepper *stepper = nullptr;

// ----- HELPERS -----
long mm_to_steps(float mm) {
  return (long)(mm * STEPS_PER_MM);
}

uint32_t mm_per_s_to_hz(float mm_per_s) {
  return (uint32_t)(mm_per_s * STEPS_PER_MM);
}


void wait_for_stop() {
  while (stepper->isRunning()) {
    delay(1);
  }
}

// ----- MAIN -----
void run_cycles(int cycles) {
  for (int i = 0; i < cycles; i++) {
    Serial.print("cycle "); Serial.print(i + 1); Serial.print("/"); Serial.println(cycles);

    // Forward
    stepper->setSpeedInHz(mm_per_s_to_hz(FORWARD_SPEED));
    stepper->setAcceleration(FORWARD_ACCEL);
    stepper->move(mm_to_steps(DISTANCE));
    Serial.println("moving forward");
    wait_for_stop();

    // Pause
    Serial.println("pausing");
    delay(PAUSE_MS);

    // Return
    stepper->setSpeedInHz(mm_per_s_to_hz(RETURN_SPEED));
    stepper->setAcceleration(RETURN_ACCEL);
    stepper->move(-mm_to_steps(DISTANCE));
    Serial.println("moving back");
    wait_for_stop();

    // Pause
    Serial.println("pausing");
    delay(PAUSE_MS);

    if (Serial.available()) break;
  }

  while (Serial.available()) Serial.read();  // flush stop input
  Serial.println("done");
  Serial.println("enter distance in mm, or \"go [n]\" to run cycles:");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("dart-barrel-tester: starting");

  engine.init();
  stepper = engine.stepperConnectToPin(STEP_PIN);
  assert(stepper != nullptr);
  stepper->setDirectionPin(DIR_PIN);
  stepper->setEnablePin(LED_BUILTIN, false);
  stepper->setAutoEnable(true);

  run_cycles(CYCLES);
}

void loop() {
  if (!Serial.available()) return;

  String input = Serial.readStringUntil('\n');
  input.trim();
  if (input.length() == 0) return;

  if (input.startsWith("go")) {
    int n = input.length() > 3 ? input.substring(3).toInt() : CYCLES;
    run_cycles(n > 0 ? n : CYCLES);
    return;
  }

  float dist = input.toFloat();
  Serial.print("moving ");
  Serial.print(dist);
  Serial.println("mm");

  stepper->setSpeedInHz(mm_per_s_to_hz(MANUAL_SPEED));
  stepper->setAcceleration(MANUAL_ACCEL);
  stepper->move(mm_to_steps(dist));
  wait_for_stop();

  Serial.println("done — enter distance in mm:");
}
