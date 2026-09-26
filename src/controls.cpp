#include "robot_config.hpp" 
#include "controls.hpp"
using namespace pros;       //<----- important because we're using stuff from pros and lemlib

Controller controller = Controller(E_CONTROLLER_MASTER);

int leftY;
int rightX;

void driveControls() {
        leftY = controller.get_analog(E_CONTROLLER_ANALOG_LEFT_Y);
        rightX = controller.get_analog(E_CONTROLLER_ANALOG_RIGHT_X);
        chassis.arcade(leftY, rightX);
    }

void liftControls() {
    // moving up:
    // if we press R1 on controller:
        if (controller.get_digital(E_CONTROLLER_DIGITAL_R1)) {
            lift.move(127);
        } 
    // moving down:
    // if we press R2:
        else if (controller.get_digital(E_CONTROLLER_DIGITAL_R2)) {
            lift.move(-70);
        } 
    // to make sure the arm doesn't keep moving after we stop pressing the buttons
    // to conserve battery
        else {
            lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            lift.move(0);
        }
}

void clawControls() {
    if (controller.get_digital_new_press(E_CONTROLLER_DIGITAL_B)) {
        // if (!claw_open) {
        //     claw.set_value(true);
        //     claw_open = true;
        // } else {
        //     claw.set_value(false);
        //     claw_open = false;
        // }
        claw_open = !claw_open;   // starts out false, so this makes it opposite and turns it to true
        claw.set_value(claw_open); // we have two to check whether the claw is open or not
        // if you run it again, the claw closes
    }

    if (controller.get_digital_new_press(E_CONTROLLER_DIGITAL_DOWN)) {
        // if (!claw_flipped) {
        //     rotate.set_value(true);
        //     claw_flipped = true;
        // } else {
        //     rotate.set_value(false);
        //     claw_flipped = false;
        // }
        claw_flipped = !claw_flipped;
        rotate.set_value(claw_flipped);
        // same logic as above
    }

    if (controller.get_digital_new_press(E_CONTROLLER_DIGITAL_A)) {
        // if (!claw_up) {
        //     vertical_flip.set_value(true);
        //     claw_up = true;
        // } else {
        //     vertical_flip.set_value(false);
        //     claw_up = false;
        // }
        claw_up = !claw_up;
        vertical_flip.set_value(claw_up);
        // same logic as above
    }
}
//no more intake
void intakeControls() {
        if (controller.get_digital(E_CONTROLLER_DIGITAL_L1)) {
            intake_move(false);
        } else if (controller.get_digital(E_CONTROLLER_DIGITAL_L2)) {
            intake_move(true);
        } else {
            intake_stop();
        }
    }

// multiple actions
// when you intake and put it into the claw
void macros() {
    if (controller.get_digital_new_press(E_CONTROLLER_DIGITAL_X)) {
    openClaw();
    lift_move(75);
    // delay(500);
    flipVertical(true);
    delay(500);
    lift_move(45);
    }
    
    if (controller.get_digital_new_press(E_CONTROLLER_DIGITAL_Y)) {
        openClaw();
        flipVertical(false);
        lift_move(0);
    }
}
