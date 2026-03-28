#include "StepperMotor.h"

// ----- MOTION PARAMETERS -----

const int   MOTOR_STEPS_PER_REV = 200;
const int   MICROSTEPS         = 8;
const float LEAD_SCREW_PITCH   = 5.0;  // mm per revolution
const float STEPS_PER_MM       = (MOTOR_STEPS_PER_REV * MICROSTEPS) / LEAD_SCREW_PITCH;
const float DISTANCE          = 105.0;  // mm
const float FORWARD_SPEED     = 130.0;  // mm/s
const float RETURN_SPEED      = 130.0;  // mm/s
const float ACCEL_DISTANCE    = 25.0;   // mm to reach full speed
const float FORWARD_ACCEL     = (FORWARD_SPEED * FORWARD_SPEED) / (2.0 * ACCEL_DISTANCE);  // mm/s^2
const float RETURN_ACCEL      = (RETURN_SPEED  * RETURN_SPEED)  / (2.0 * ACCEL_DISTANCE);  // mm/s^2
const float MANUAL_SPEED      = 25.0;   // mm/s
const float MANUAL_ACCEL      = 100.0;  // mm/s^2
const int   CYCLES            = 10;
const unsigned long PAUSE_MS  = 1000;

// ----- PINS -----
const uint8_t STEP_PIN = 16;
const uint8_t DIR_PIN  = 17;

// ----- GLOBALS -----
FastAccelStepperEngine engine = FastAccelStepperEngine();
StepperMotor *motor = nullptr;

// ----- MAIN -----
void run_cycles(int cycles) {
  for (int i = 0; i < cycles; i++) {
    Serial.print("cycle "); Serial.print(i + 1); Serial.print("/"); Serial.println(cycles);

    // Forward
    motor->move(DISTANCE, FORWARD_SPEED, FORWARD_ACCEL);
    Serial.println("moving forward");
    motor->wait_for_stop();

    // Pause
    Serial.println("pausing");
    delay(PAUSE_MS);

    // Return
    motor->move(-DISTANCE, RETURN_SPEED, RETURN_ACCEL);
    Serial.println("moving back");
    motor->wait_for_stop();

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
  motor = new StepperMotor(STEPS_PER_MM, STEP_PIN, DIR_PIN, LED_BUILTIN, /*invert_dir=*/false, /*enable_active_low=*/false);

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
  Serial.print("moving "); Serial.print(dist); Serial.println("mm");

  motor->move(dist, MANUAL_SPEED, MANUAL_ACCEL);
  motor->wait_for_stop();

  Serial.println("done — enter distance in mm:");
}
