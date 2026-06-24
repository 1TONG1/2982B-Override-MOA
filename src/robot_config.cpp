#include "lemlib/api.hpp" // IWYU pragma: keep
#include "robot_config.hpp"
#include "pros/motors.h" // IWYU pragma: keep
using namespace pros;
using namespace lemlib;

// -- DRIVETRAIN -- //
MotorGroup left_motors({10, 9, -8}, MotorGearset::blue);
MotorGroup right_motors({-7, -6, 5}, MotorGearset::blue);

Drivetrain drivetrain(&left_motors,
                    &right_motors,
                    11,
                    Omniwheel::NEW_275,
                    450,
                    2
);

// -- ODOMETRY -- // 

Imu imu(20);

Rotation vertical_tracking_sensor(-15);

TrackingWheel vertical_tracking_wheel(&vertical_tracking_sensor,
                                        2, 
                                        0.5);

OdomSensors sensors(&vertical_tracking_wheel,
                    nullptr,
                    nullptr,
                    nullptr,
                    &imu);

// -- PID -- //
// lateral PID controller
ControllerSettings lateral_controller(10, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              3, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in inches
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in inches
                                              500, // large error range timeout, in milliseconds
                                              20 // maximum acceleration (slew)
);

// angular PID controller
ControllerSettings angular_controller(2, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              10, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in degrees
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in degrees
                                              500, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

// input curve for throttle input during driver control
ExpoDriveCurve throttle_curve(3, // joystick deadband out of 127
                                     10, // minimum output where drivetrain will move out of 127
                                     1.019 // expo curve gain
);

// input curve for steer input during driver control
ExpoDriveCurve steer_curve(3, // joystick deadband out of 127
                                  10, // minimum output where drivetrain will move out of 127
                                  1.019 // expo curve gain
);

// create the chassis
Chassis chassis(drivetrain,
                        lateral_controller,
                        angular_controller,
                        sensors,
                        &throttle_curve, 
                        &steer_curve
);

// -- CLAW STATE -- //
bool claw_open = false;
bool claw_flipped = false;
bool claw_up = true;

// -- LIFT -- //
MotorGroup lift({-12, 13}, MotorGearset::red);

const double GEAR_RATIO = 7.0;

void lift_move(double degrees) {
    // double armDegrees = 600.0;
    // lift.tare_position();
    // lift.move_absolute(armDegrees * GEAR_RATIO, 100);

    // auto start = pros::millis();
    // while (lift.get_position() < (armDegrees * GEAR_RATIO) - 5 && pros::millis() - start < 2000) {
    //     pros::delay(10);
    // }
    // lift.brake();}
    lift.tare_position();
    lift.move_absolute(degrees * GEAR_RATIO, 100);
}

// -- CLAW -- //
adi::DigitalOut claw('A', false);
adi::DigitalOut rotate('H', false);
adi::DigitalOut vertical_flip('E', true);

void openClaw() {
    claw.set_value(true);
}
void closeClaw() {
    claw.set_value(false);
}

void rotateClaw() {
    if (claw_flipped == false) {
        rotate.set_value(true);
    } else if (claw_flipped == true) {
        rotate.set_value(false);
    }
}

void flipVertical() {
    if (claw_up == true) {
        vertical_flip.set_value(false);
    } else if (claw_up == false) {
        vertical_flip.set_value(true);
    }
}

// -- INTAKE -- //
Motor intake1(14, MotorGearset::blue);

void intake_move(bool intake) {
    if (intake) {
        intake1.move(127);
    } else {
        intake1.move(-127);
    }
}
void intake_stop() {
    intake1.move(0);
}