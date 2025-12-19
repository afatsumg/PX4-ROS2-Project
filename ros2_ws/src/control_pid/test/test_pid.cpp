#include <gtest/gtest.h>
#include "control_pid/pid.hpp"

TEST(PIDTest, ZeroErrorGivesZeroOutput)
{
  PID pid(1.0, 0.0, 0.0);
  double output = pid.compute(1.0, 1.0, 0.1);
  EXPECT_DOUBLE_EQ(output, 0.0);
}

TEST(PIDTest, ProportionalControl)
{
  PID pid(2.0, 0.0, 0.0);
  double output = pid.compute(1.0, 0.0, 0.1);
  EXPECT_DOUBLE_EQ(output, 2.0);
}
