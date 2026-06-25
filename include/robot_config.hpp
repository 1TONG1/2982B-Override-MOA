#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motors.h" // IWYU pragma: keep
#include "pros/adi.hpp" // IWYU pragma: keep

using namespace pros;
using namespace lemlib;

// DRIVETRAIN + CHASSIS
extern MotorGroup left_motors;
extern MotorGroup right_motors;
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

// LIFT
extern MotorGroup lift;
extern void lift_move(double degrees);

// CLAW
extern adi::DigitalOut claw;
extern adi::DigitalOut rotate;
extern adi::DigitalOut vertical_flip;

extern void openClaw();
extern void closeClaw();
extern void rotateClaw(bool up_down);
extern void flipVertical(bool up_down);

extern bool claw_open;
extern bool claw_flipped;
extern bool claw_up;

// INTAKE
extern Motor intake1;
extern void intake_move(bool intake);
extern void intake_stop();