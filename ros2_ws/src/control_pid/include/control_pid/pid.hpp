#pragma once

class PID
{
public:
  PID(double kp, double ki, double kd);

  double compute(double setpoint, double measurement, double dt);

  void reset();

private:
  double kp_;
  double ki_;
  double kd_;

  double prev_error_;
  double integral_;
};
