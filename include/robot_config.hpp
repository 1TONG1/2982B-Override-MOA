#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/distance.hpp"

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
extern Motor lift1;
extern Motor lift2;
extern const float GEAR_RATIO;
extern void lift_move(double degrees);
extern float lift_pos();

// CLAW
extern adi::DigitalOut claw;
extern adi::DigitalOut rotate;
extern adi::DigitalOut vertical_flip;

extern void openClaw();
extern void closeClaw();
extern void rotateClaw(bool down_up);
extern void flipVertical(bool down_up);

extern bool claw_open;
extern bool claw_flipped;
extern bool claw_up;

// INTAKE
extern Motor intake1;
extern void intake_move(bool intake);
extern void intake_stop();

// DISTANCE
extern Distance dist_front;
extern Distance dist_left;
extern Distance dist_right;
extern Distance dist_back;

enum class Sensors {FRONT, BACK, LEFT, RIGHT};

extern const double dist_front_sensor_offset;
extern const double dist_left_sensor_offset;
extern const double dist_right_sensor_offset;
extern const double dist_back_sensor_offset;

static double mount_angle(Sensors oneOfFourSides);
static double wrap180(double angle);

extern const double half_field;

extern double sensor_dist;
extern double heading;
extern double sensor_dir;
extern double wall_dir;
extern double angle_error;
extern double wall_to_center;
extern double robot_from_middle;
extern Pose pose;

extern void generic_reset(Distance &sensor, Sensors oneOfFourSides, double sensor_offset, double setup_offset_x, double setup_offset_y);

extern void front_reset(double setup_offset_x, double setup_offset_y);
extern void left_reset(double setup_offset_x, double setup_offset_y);
extern void right_reset(double setup_offset_x, double setup_offset_y);
extern void back_reset(double setup_offset_x, double setup_offset_y);

extern void bottom_left_reset();
extern void bottom_right_reset();