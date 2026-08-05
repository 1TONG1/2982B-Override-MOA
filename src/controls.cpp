#include "robot_config.hpp" 
#include "controls.hpp"
using namespace pros;

Controller controller = Controller(E_CONTROLLER_MASTER);

int leftY;
int rightX;

void driveControls() {
        leftY = controller.get_analog(E_CONTROLLER_ANALOG_LEFT_Y);
        rightX = controller.get_analog(E_CONTROLLER_ANALOG_RIGHT_X);
        chassis.arcade(leftY, rightX);
    }

void liftControls() {
        if (controller.get_digital(E_CONTROLLER_DIGITAL_R1)) {
            lift.move(127);
        } else if (controller.get_digital(E_CONTROLLER_DIGITAL_R2)) {
            lift.move(-80);
        } else {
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
        claw_open = !claw_open;
        claw.set_value(claw_open);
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
    }
}

void intakeControls() {
        if (controller.get_digital(E_CONTROLLER_DIGITAL_L1)) {
            intake_move(false);
        } else if (controller.get_digital(E_CONTROLLER_DIGITAL_L2)) {
            intake_move(true);
        } else {
            intake_stop();
        }
    }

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
