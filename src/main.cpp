#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motors.h"
#include "robot_config.hpp"
#include "controls.hpp"
#include "autos.hpp".
using namespace std;

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
    lift.tare_position_all();
    lift1.tare_position();
    lift2.tare_position();
    vertical_flip.set_value(false);
    lcd::initialize();
    chassis.calibrate();
    chassis.setBrakeMode(E_MOTOR_BRAKE_COAST);
    lift.set_brake_mode_all(E_MOTOR_BRAKE_HOLD);
    lift1.set_brake_mode(E_MOTOR_BRAKE_HOLD);
    lift2.set_brake_mode(E_MOTOR_BRAKE_HOLD);
    intake1.set_brake_mode(E_MOTOR_BRAKE_COAST);
    Task screen_task([&]() {
		while (true) {
            // print robot location to the brain screen
            lcd::print(0, "X: %f", chassis.getPose().x); // x
            lcd::print(1, "Y: %f", chassis.getPose().y); // y
            lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // cout << "(" << chassis.getPose().x << ", " << chassis.getPose().y << "), " << endl;
            lcd::print(3, "Lift deg: %.1f", lift_pos() / GEAR_RATIO);
            // lcd::print(4, "L1: %.0f  L2: %.0f", lift1.get_position(), lift2.get_position());
            // delay to save resources
            pros::delay(50);
        }
        chassis.turnToHeading(90, 3000);
	});
    // autonomous();
} 
/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
    // rotateClaw(false);
    // lift_move(20);
    // vertical_flip.set_value(false);
    // lift_move(-20);
    // lift.tare_position_all();
    chassis.setPose(0, 0, 0);
    // sawp();
    // threePinBottom();
    // threePinRight();
    // fivePinBottom();
    // fivePinRight();
    // skills();
    chassis.moveToPoint(0, 24, 3000);
    pros::delay(500);
    chassis.turnToHeading(90, 3000);
    pros::delay(500);
    chassis.moveToPoint(24,24, 3000);
    pros::delay(500);
    chassis.turnToHeading(90, 3000);
    pros::delay(500);
    chassis.moveToPoint(24,0,3000);
    pros::delay(500);
    chassis.turnToHeading(90, 3000);
    pros::delay(500);
    chassis.moveToPoint(0,0, 3000);

    

    //select which path to use and uncomment them, and comment all the rest
    // this is to avoid conflict in the team between the two autonomous robots
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
    //while code is still running:
    while (true) {
        // run these functions for all the things the controller needs to control
        driveControls();
        liftControls();
        clawControls();
        intakeControls();
        macros();
        delay(10);
    }
}