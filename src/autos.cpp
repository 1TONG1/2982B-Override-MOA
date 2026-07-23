#include "autos.hpp"
#include "pros/motors.h" // IWYU pragma: keep
#include "robot_config.hpp" // IWYU pragma: keep
#include "pros/rtos.hpp" // IWYU pragma: keep

using namespace pros;

void sawp() {
// // TOGGLE
//     chassis.arcade(80, 0);
//     delay(300);
//     chassis.arcade(0, 0);
//     delay(200);
//     chassis.arcade(-127, 0);
//     delay(300);
//     chassis.arcade(80, 0);
//     delay(300);
//     chassis.arcade(0, 0);
//     delay(200);
//     chassis.arcade(-100, 0);
//     delay(300);
//     chassis.arcade(0, 0);

// // ALLIANCE GOAL
//     lift_move(35);
//     chassis.moveToPoint(0, 16.5, 750);
//     chassis.turnToPoint(-17, 16.5, 500, {.forwards = false});
//     chassis.moveToPoint(-17, 16.5, 750, {.forwards = false, .maxSpeed = 80}, false);
//     openClaw();
//     delay(200);
//     chassis.moveToPoint(0, 16.5, 750);
//     lift_move(10);
//     chassis.turnToPoint(-20, 3, 500, {.forwards = false});
//     chassis.moveToPoint(-20, 3, 500, {.forwards = false, .maxSpeed = 80});
//     chassis.moveToPose(-21, -1, 0, 750, {.forwards = false, .lead = 0, .maxSpeed = 40}, false);
//     delay(200);
//     closeClaw();

chassis.setPose(0, 0, 135);
// ALLIANCE GOAL
    lift_move(5); // 15
    chassis.moveToPoint(-7.5, 7.5, 750, {.forwards = false, .maxSpeed = 80}, false); // 6.7
    openClaw();
    delay(400);
    chassis.moveToPoint(-3.5, 3.5, 500);
    chassis.turnToPoint(-7, 0, 500, {.forwards = false}); // -7
    chassis.moveToPoint(-7, 0, 750, {.forwards = false, .maxSpeed = 80});
    lift_move(-5);
    chassis.swingToHeading(5, DriveSide::RIGHT, 900, {}, false); // 10, 850
    closeClaw();
    chassis.swingToHeading(135, DriveSide::RIGHT, 750, {});
    lift_move(120);
    chassis.moveToPoint(-7, 7, 750, {.forwards = false, .maxSpeed = 40}, false);
    // delay(100);
    lift_move(100);
    // delay(200)
    openClaw();
    chassis.moveToPoint(2, -2, 750);
    lift_move(10);
    chassis.turnToPoint(-24, -2, 500, {.forwards = false});
    chassis.moveToPoint(-24, -2, 1000, {.forwards = false}, false); // 750
    chassis.turnToHeading(95, 250, {}, false);
    back_reset(0, 0);
    right_reset(0, 0);
    chassis.turnToPoint(-42, -52, 500, {.forwards = false});
    chassis.moveToPoint(-42, -52, 850, {.forwards = false, .maxSpeed = 40});
    delay(350);
    closeClaw();
    lift_move(15);
    chassis.turnToPoint(-28, -47, 750, {.forwards = false});
    lift_move(210);
    chassis.moveToPoint(-28, -47, 750, {.forwards = false, .maxSpeed = 60}, false);
    lift_move(160);
    openClaw();
    // chassis.turnToPoint(-30, 4, 500, {.forwards = false});
    // chassis.moveToPoint(-30, 4, 850, {.forwards = false, .maxSpeed = 40});
    // delay(450);
    // closeClaw();
    // lift_move(15);
    // chassis.turnToPoint(-16, 9, 750, {.forwards = false});
    // lift_move(210);
    // chassis.moveToPoint(-16, 9, 750, {.forwards = false, .maxSpeed = 60}, false);
    // lift_move(160);
    // // delay(400);
    // openClaw();
    chassis.moveToPoint(-42, -52, 500);
    lift_move(10);
    chassis.turnToPoint(-42, -30, 500, {.forwards = false});
    chassis.moveToPoint(-42, -30, 1000, {.forwards = false});
    delay(850);
    closeClaw();
}

void bottomQuadrant();

void rightQuadrant();

void allianceGoals();

void midRush();

void skills();