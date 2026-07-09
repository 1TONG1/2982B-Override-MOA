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
    lift_move(15, 250);
    chassis.moveToPoint(-6.8, 6.8, 750, {.forwards = false, .maxSpeed = 80}, false); // 7.6
    openClaw();
    delay(400);
    chassis.moveToPoint(-3.5, 3.5, 500);
    chassis.turnToPoint(-7, 0, 500, {.forwards = false}); // -7
    chassis.moveToPoint(-7, 0, 750, {.forwards = false, .maxSpeed = 80});
    lift_move(0, 250);
    chassis.swingToHeading(5, DriveSide::RIGHT, 1000, {}, false); // 10, 850
    closeClaw();
    chassis.swingToHeading(135, DriveSide::RIGHT, 750, {});
    lift_move(120, 100);
    chassis.moveToPoint(-7, 7, 750, {.forwards = false, .maxSpeed = 40}, false);
    delay(100);
    lift_move(100, 500);
    // delay(200);
    openClaw();
    chassis.moveToPoint(2, -2, 750);
    lift_move(10, 750);
    chassis.turnToPoint(-20, -3, 500, {.forwards = false});
    chassis.moveToPoint(-20, -3, 750, {.forwards = false});
    chassis.turnToPoint(-29.5, 5, 500, {.forwards = false});
    chassis.moveToPoint(-29.5, 5, 600, {.forwards = false, .maxSpeed = 60});
    delay(500);
    closeClaw();
    lift_move(15, 250);
    chassis.turnToPoint(-16, 7, 750, {.forwards = false});
    chassis.moveToPoint(-16, 7, 1000, {.forwards = false, .maxSpeed = 60});
    lift_move(200, 1500);
    lift_move(160, 500);
    // delay(400);
    openClaw();
}

void bottomQuadrant();

void rightQuadrant();

void allianceGoals();

void midRush();

void skills();