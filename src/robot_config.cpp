#include "lemlib/api.hpp"
#include "robot_config.hpp"
#include "pros/motors.h"
using namespace pros;
using namespace lemlib;


// -- DRIVETRAIN -- //
MotorGroup left_motors({1, 2, 3}, MotorGearset::blue);
MotorGroup right_motors({4, 5, 6}, MotorGearset::blue);

Drivetrain drivetrain(&left_motors,
                    &right_motors,
                    11,
                    Omniwheel::NEW_275,
                    450,
                    2
);

// -- ODOMETRY -- // 

Imu imu(20);

Rotation vertical_tracking_sensor(9);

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

Chassis chassis(drivetrain, 
                lateral_controller, 
                angular_controller, 
                sensors);

// -- LIFT -- //
MotorGroup lift_motors({7, 8}, MotorGearset::red);

adi::DigitalOut horizontal_flip('A', true);
adi::DigitalOut vertical_flip('B', true);
