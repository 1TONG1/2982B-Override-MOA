#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motors.h" // IWYU pragma: keep
#include "pros/adi.hpp" // IWYU pragma: keep
using namespace pros;

class liftPID {
    double target_theta;
    double current_theta;
    double kP;
    double kI;
    double kD;
    double error = target_theta - current_theta;
};