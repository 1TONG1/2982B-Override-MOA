#include "lemlib/api.hpp" // IWYU pragma: keep
#include "robot_config.hpp" 
#include "pros/distance.hpp"
#include <cmath>

#define HALF_FIELD 70.875
#define DIST_FRONT_SENSOR_OFFSET 0.5
#define DIST_LEFT_SENSOR_OFFSET  5.5
#define DIST_RIGHT_SENSOR_OFFSET 5.5
#define DIST_BACK_SENSOR_OFFSET  4.0

using namespace pros;
using namespace lemlib;

// -- DRIVETRAIN -- //
MotorGroup left_motors({10, 9, -8}, MotorGearset::blue); /////////////////////
MotorGroup right_motors({7, -6, -5}, MotorGearset::blue);/////////////////////

Drivetrain drivetrain(&right_motors,
                    &left_motors,
                    11,
                    Omniwheel::NEW_275,
                    450,
                    8
);

// -- ODOMETRY -- // 
Imu imu(16); //////////////////////////////////////////////////////////////////

Rotation vertical_tracking_sensor(-15); ///////////////////////////////////////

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
ControllerSettings lateral_controller(        1.5, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              8, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in inches
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in inches
                                              500, // large error range timeout, in milliseconds
                                              20 // maximum acceleration (slew)
);

// angular PID controller
ControllerSettings angular_controller(2, // proportional gain (kP) // 2, 15
                                              0, // integral gain (kI)
                                              15, // derivative gain (kD)
                                              3, // anti windup
                                              0.5, // small error range, in degrees
                                              100, // small error range timeout, in milliseconds
                                              1.5, // large error range, in degrees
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

// -- CLAW STATES -- //
bool claw_open = false;  // claw starts closed
bool claw_flipped = false;
bool claw_up = true;

// -- LIFT -- //
MotorGroup lift({-12, 13}, MotorGearset::red); //////////////////////////////

Motor lift1(-12, MotorGearset::red);/////////////////////////////////////////
Motor lift2(13, MotorGearset::red);//////////////////////////////////////////

const float GEAR_RATIO = 7.0;

void lift_move(double degrees) {
    float target = degrees * GEAR_RATIO;

    lift.move_absolute(target, 60);

    auto start = pros::millis();
    while (fabs(lift.get_position() - target) > 5 && pros::millis() - start < 3000) {
        delay(10);
    }
    lift.brake();


    // lemlib::PID liftPID(5.0, 0.0, 3.0, 10.0, false);

    // double startTime = pros::millis();

    // while (pros::millis() - startTime < timeout) {
    //     double error = degrees - lift_pos();
    //     double output = liftPID.update(error);

    //     if (output > 12000.0) {
    //         output = 12000.0;
    //     } else if (output < -12000.0) {
    //         output = -12000.0;
    //     }

    //     lift.move_voltage(output);

    //     if (fabs(error) < 3.0) {
    //         break;
    //     }

    //     pros::delay(10);
    // }
    // lift.brake();


    // double startTime = pros::millis();
    // double error = 0;
    // double lastError = 0;
    // double integral = 0;
    // double derivative = 0;
    // double output = 0;

    // double kP = 5;
    // double kI = 0.0;
    // double kD = 3;
    // while (pros::millis() - startTime < timeout) {
    //     error = degrees - (-1 * lift_pos());
    //     integral += error;
    //     derivative = error - lastError;
    //     output = kP * error + kI * integral + kD * derivative;

    //     // clamp to red cartridge velocity range (-100 to 100 RPM)
    //     // output = fmax(-120000.0, fmin(12000.0, output));
    //     lift.move_voltage(output);

    //     lastError = error;
    //     if (fabs(error) < 3) {
    //         break;
    //     }
    //     delay(10);
    // } 
    // lift.brake();
}

float lift_pos() {
    return (lift1.get_position() + lift2.get_position()) / 2.0f;
}

// -- CLAW -- //
adi::DigitalOut claw('A', false);
adi::DigitalOut rotate('H', false);
adi::DigitalOut vertical_flip('E', true);

void openClaw() {
    claw.set_value(true);
    claw_open = true;
}
void closeClaw() {
    claw.set_value(false);
    claw_open = false;
}

void rotateClaw(bool down_up) {
    rotate.set_value(down_up);
}

void flipVertical(bool down_up) {
    vertical_flip.set_value(down_up);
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

// -- DISTANCE -- //
Distance dist_front(21);
Distance dist_left(17);
Distance dist_right(18);
Distance dist_back(19);

const double half_field = 70.875;

// direction the sensor points, relative to the robot's front
static double mount_angle(Sensors oneOfFourSides){
    switch (oneOfFourSides) {
        case Sensors :: FRONT : return 0;
        case Sensors :: RIGHT: return 90;
        case Sensors :: BACK : return 180;
        case Sensors :: LEFT : return 270;
    }
    return 0;
}

// wrap an angle into [-180, 180)
static double wrap180(double angle) {
    angle = fmod(angle + 180.0, 360.0);
    if (angle < 0) angle += 360.0; 
    return angle - 180.0;
}

void generic_reset(Distance& sensor, Sensors oneOfFourSides, double sensor_offset, double setup_offset_x, double setup_offset_y) {
    // We use trig to find the angle from the perpendicular of the distance sensor to the wall and 
    // the perpendicular of the wall to the distance sensor:
    // |
    // |.  /
    // |. /
    // |-----------
    // |
    // then we can find
    double sensor_dist = sensor.get_distance() / 25.4;

    if (sensor_dist <= 0 || sensor_dist > 40) {
        return;
    }

    double heading = fmod(chassis.getPose().theta, 360.0);
    if (heading < 0) heading += 360.0;

    // global direction the sensor is pointing
    double sensor_dir = fmod(heading + mount_angle(oneOfFourSides), 360.0);
    if (sensor_dir < 0) sensor_dir += 360.0;

    // the wall it's looking at is the nearest cardinal direction
    double wall_dir = fmod(round(sensor_dir / 90.0) * 90.0, 360.0);
    double angle_error = wrap180(sensor_dir - wall_dir);

    // if the robot is too tilted: the ray may be clipping an adjacent wall or a field element, so don't reset
    if (fabs(angle_error) > 30.0) {
        return;
    }

    // we add the distance offset at an angle because it may not always lie on the same line as the line from the distance sensor perpendicular to the wall
    double wall_to_center = (sensor_dist + sensor_offset * (cos(angle_error * M_PI/180.0))) * cos(angle_error * M_PI / 180.0); //angle_error * M_PI/180 is to convert the angle to radians
    

    double robot_from_middle = half_field - wall_to_center;

    Pose pose = chassis.getPose();
    double old_x = pose.x, old_y = pose.y;

    switch ((int)wall_dir) {
        case 0:   pose.y =  robot_from_middle - setup_offset_y; break;
        case 90:  pose.x =  robot_from_middle - setup_offset_x; break;
        case 180: pose.y = -robot_from_middle - setup_offset_y; break;
        case 270: pose.x = -robot_from_middle - setup_offset_x; break;
    }

    chassis.setPose(pose.x, pose.y, pose.theta);
}

void front_reset(double setup_offset_x, double setup_offset_y) {
    // Experimental code: 
    // Was supposed to check which coordinate, x, or y to update, but didn't work out
    // double front_dist = dist_front.get_distance() / 25.4;

    // double heading = chassis.getPose().theta;

    // double wall_to_center = front_dist * cos(heading) + DIST_FRONT_SENSOR_OFFSET;

    // float pose = (HALF_FIELD - wall_to_center);

    // if (resettingX == true && positive == true)
    //     chassis.setPose(pose, chassis.getPose().y, heading);
    // else if (resettingX == true && positive == false)
    //     chassis.setPose(-pose, chassis.getPose().y, heading);
    // else if (resettingX == false && positive == true)
    //     chassis.setPose(chassis.getPose().x, pose, heading);
    // else if (resettingX == false && positive == false)
    //     chassis.setPose(chassis.getPose().x, -pose, heading);
    generic_reset(dist_front, Sensors::FRONT, DIST_FRONT_SENSOR_OFFSET, setup_offset_x, setup_offset_y);
}

void left_reset(double setup_offset_x, double setup_offset_y) {
    // double left_dist = dist_left.get_distance() / 25.4;

    // double heading = chassis.getPose().theta;

    // double wall_to_center = left_dist * cos(heading - 270) + DIST_LEFT_SENSOR_OFFSET;
    
    // float pose = (HALF_FIELD - cos(heading - 270) * (left_dist + DIST_LEFT_SENSOR_OFFSET));

    // if (resettingX == true && positive == true)
    //     chassis.setPose(pose, chassis.getPose().y, heading);
    // else if (resettingX == true && positive == false)
    //     chassis.setPose(-pose, chassis.getPose().y, heading);
    // else if (resettingX == false && positive == true)
    //     chassis.setPose(chassis.getPose().x, pose, heading);
    // else if (resettingX == false && positive == false)
    //     chassis.setPose(chassis.getPose().x, -pose, heading);

    generic_reset(dist_left, Sensors::LEFT, DIST_LEFT_SENSOR_OFFSET, setup_offset_x, setup_offset_y);

    // double back_dist = dist_back.get_distance() / 25.4;
    // double right_dist = dist_left.get_distance() / 25.4;

    // // Ignore invalid readings
    // if (dist <= 0 || dist > 20)
    //     return;

    // double angleError_x = fabs(imu.get_heading() - 180);
    // double angleError_y = fabs(imu.get_heading() - 270);

    // double perpendicularDist_x = back_dist * cos(angleError_x * M_PI / 180.0);
    // double perpendicularDist_y = right_dist * cos(angleError_y * M_PI / 180.0);

    // // Distance from wall to robot center
    // double wall_to_center_x = perpendicularDist_x + dist_back_sensor_offset;
    // double wall_to_center_y = perpendicularDist_y + dist_left_sensor_offset;

    // double robot_from_middle_x = half_field - wall_to_center_x;
    // double robot_from_middle_y = half_field - wall_to_center_y;

    // double robotX = fabs(setup_offset_x - robot_from_middle_x);
    // double robotY = fabs(setup_offset_y - robot_from_middle_y);

    // auto pose = chassis.getPose();

    // chassis.setPose(robotX, robotY, pose.theta);
}

void right_reset(double setup_offset_x, double setup_offset_y) {
    // double right_dist = dist_right.get_distance() / 25.4;

    // double heading = chassis.getPose().theta;

    // double wall_to_center = right_dist * cos(heading - 90) + DIST_RIGHT_SENSOR_OFFSET;

    // float pose = HALF_FIELD - wall_to_center;

    // if (resettingX == true && positive == true)
    //     chassis.setPose(pose, chassis.getPose().y, heading);
    // else if (resettingX == true && positive == false)
    //     chassis.setPose(-pose, chassis.getPose().y, heading);
    // else if (resettingX == false && positive == true)
    //     chassis.setPose(chassis.getPose().x, pose, heading);
    // else if (resettingX == false && positive == false)
    //     chassis.setPose(chassis.getPose().x, -pose, heading);

    generic_reset(dist_right, Sensors::RIGHT, DIST_RIGHT_SENSOR_OFFSET, setup_offset_x, setup_offset_y);
}

void back_reset(double setup_offset_x, double setup_offset_y) {
    // double back_dist = dist_back.get_distance() / 25.4;

    // double heading = chassis.getPose().theta;

    // double wall_to_center = back_dist * cos(heading - 180) + DIST_BACK_SENSOR_OFFSET;

    // float pose = (HALF_FIELD - wall_to_center);

    // if (resettingX == true && positive == true)
    //     chassis.setPose(pose, chassis.getPose().y, heading);
    // else if (resettingX == true && positive == false)
    //     chassis.setPose(-pose, chassis.getPose().y, heading);
    // else if (resettingX == false && positive == true)
    //     chassis.setPose(chassis.getPose().x, pose, heading);
    // else if (resettingX == false && positive == false)
    //     chassis.setPose(chassis.getPose().x, -pose, heading);

    generic_reset(dist_back, Sensors::BACK, DIST_BACK_SENSOR_OFFSET, setup_offset_x, setup_offset_y);
}

void bottom_left_reset() {
    // double back_dist = dist_back.get_distance() / 25.4;
    // double right_dist = dist_right.get_distance() / 25.4;

    // double heading = chassis.getPose().theta;

    // // float abs_x = -(HALF_FIELD - cos(heading - 180) * (back_dist + DIST_BACK_SENSOR_OFFSET));
    // // float abs_y = -(HALF_FIELD - cos(heading - 90) * (right_dist + DIST_RIGHT_SENSOR_OFFSET));

    // float abs_x = -(HALF_FIELD - (cos(heading - 180) * back_dist + DIST_BACK_SENSOR_OFFSET));
    // float abs_y = -(HALF_FIELD - (cos(heading - 90) * right_dist + DIST_RIGHT_SENSOR_OFFSET));
    
    // chassis.setPose(abs_x, abs_y, heading);
    back_reset(0, 0);
    right_reset(0, 0);
}

void bottom_right_reset() {
    // double back_dist = dist_back.get_distance() / 25.4;
    // double left_dist = dist_left.get_distance() / 25.4;

    // // if ((back_dist || left_dist < 0) || (back_dist || left_dist > 40))
    // //     return;

    // double heading = chassis.getPose().theta;

    // double abs_x = HALF_FIELD - cos(heading) * (left_dist + DIST_LEFT_SENSOR_OFFSET);
    // double abs_y = HALF_FIELD - cos(heading) * (back_dist + DIST_BACK_SENSOR_OFFSET);

    // chassis.setPose(abs_x, abs_y, heading);
    back_reset(0, 0);
    left_reset(0, 0);
}