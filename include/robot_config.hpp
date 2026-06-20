#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motors.h" // IWYU pragma: keep
#include "pros/adi.hpp" // IWYU pragma: keep

using namespace pros;
using namespace lemlib;

// MOTOR GROUPS
extern MotorGroup lift_motors;
extern MotorGroup left_motors;
extern MotorGroup right_motors;

// DRIVETRAIN + CHASSIS
extern Drivetrain drivetrain;
extern OdomSensors sensors;
extern ControllerSettings lateral_controller;
extern ControllerSettings angular_controller;
extern Chassis chassis;

// SENSORS
extern Imu imu;
extern Rotation horizontal_tracking_sensor;
extern Rotation vertical_tracking_sensor;

// TRACKING WHEELS
extern TrackingWheel horizontal_tracking_wheel;
extern TrackingWheel vertical_tracking_wheel;

// PNEUMATICS
extern adi::DigitalOut horizontal_flip;
extern adi::DigitalOut vertical_flip;