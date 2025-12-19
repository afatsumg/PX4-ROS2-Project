#include "control_pid/pid.hpp"

PID::PID(double kp, double ki, double kd)
    : kp_(kp), ki_(ki), kd_(kd), prev_error_(0.0), integral_(0.0)
{
}

double PID::compute(double setpoint, double measurement, double dt)
{
  double error = setpoint - measurement;
  integral_ += error * dt;
  double derivative = (error - prev_error_) / dt;
  prev_error_ = error;

  return kp_ * error + ki_ * integral_ + kd_ * derivative;
}

void PID::reset()
{
  prev_error_ = 0.0;
  integral_ = 0.0;
}
