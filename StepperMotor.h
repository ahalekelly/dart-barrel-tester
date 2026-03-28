#pragma once
#include <FastAccelStepper.h>

extern FastAccelStepperEngine engine;

class StepperMotor {
public:
  StepperMotor(float steps_per_mm, uint8_t step_pin, uint8_t dir_pin, uint8_t enable_pin,
               bool invert_dir = false, bool enable_active_low = true)
    : _spm(steps_per_mm) {
    _s = engine.stepperConnectToPin(step_pin);
    assert(_s != nullptr);
    _s->setDirectionPin(dir_pin, !invert_dir);
    _s->setEnablePin(enable_pin, enable_active_low);
    _s->setAutoEnable(true);
  }

  void move(float mm, float mm_per_s = 0, float mm_per_s2 = 0) {
    if (mm_per_s  > 0) { _speed = mm_per_s;  _s->setSpeedInHz((uint32_t)(_speed * _spm)); }
    if (mm_per_s2 > 0) { _accel = mm_per_s2; _s->setAcceleration((uint32_t)(_accel * _spm)); }
    assert(_speed > 0 && _accel > 0);
    _s->move((long)(mm * _spm));
  }

  void move_to(float mm, float mm_per_s = 0, float mm_per_s2 = 0) {
    if (mm_per_s  > 0) { _speed = mm_per_s;  _s->setSpeedInHz((uint32_t)(_speed * _spm)); }
    if (mm_per_s2 > 0) { _accel = mm_per_s2; _s->setAcceleration((uint32_t)(_accel * _spm)); }
    assert(_speed > 0 && _accel > 0);
    _s->moveTo((long)(mm * _spm));
  }

  float get_position()              { return _s->getCurrentPosition() / _spm; }
  void  set_position(float mm)      { _s->setCurrentPosition((long)(mm * _spm)); }

  bool is_running()                 { return _s->isRunning(); }
  bool is_stopping()                { return _s->isStopping(); }

  void stop()                       { _s->stopMove(); }
  void force_stop()                 { _s->forceStop(); }

  void set_linear_accel(float mm)         { _s->setLinearAcceleration((uint32_t)(mm * _spm)); }
  void set_jump_start(float mm)           { _s->setJumpStart((uint32_t)(mm * _spm)); }
  void set_delay_to_enable(uint32_t ms)  { _s->setDelayToEnable(ms); }
  void set_delay_to_disable(uint32_t ms) { _s->setDelayToDisable(ms); }

  void wait_for_stop() {
    while (_s->isRunning()) delay(1);
  }

private:
  FastAccelStepper *_s;
  float _spm, _speed = 0, _accel = 0;
};
