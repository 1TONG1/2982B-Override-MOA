#include "autos.hpp"
#include "robot_config.hpp" // IWYU pragma: keep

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
// 0, -45

// SETUP
chassis.setPose(0, 0, 135);

// ALLIANCE GOAL
    // FIRST PIN
        lift_move(15);
        chassis.moveToPoint(-6.7, 6.7, 700, {.forwards = false, .maxSpeed = 80}, false); // 750
        lift_move(0);
        openClaw();
        delay(200);
    // SECOND PIN
        chassis.moveToPoint(-3.5, 3.5, 400); // 500
        chassis.turnToPoint(-6.8, -0.5, 500, {.forwards = false}); // -7
        chassis.moveToPoint(-6.8, -0.5, 500, {.forwards = false, .maxSpeed = 80}); // 750
        lift_move(0);
        chassis.swingToHeading(3, DriveSide::RIGHT, 650, {}, false); // 10, 900
        closeClaw();
        chassis.swingToHeading(135, DriveSide::RIGHT, 650, {}); // 750
        lift_move(120);
        chassis.moveToPoint(-7, 7, 750, {.forwards = false, .maxSpeed = 40}, false);
        // delay(100);
        lift_move(100);
        // delay(200)
        openClaw();
    // THIRD PIN
        chassis.moveToPoint(2, -4, 600); // 700
        lift_move(-5);
        chassis.turnToPoint(-24, -3.5, 350, {.forwards = false});
        chassis.moveToPoint(-24, -3.5, 850, {.forwards = false}, false); // 850
        // chassis.turnToHeading(100, 300, {}, false);
        back_reset(0, 0);
        right_reset(0, 0);
        chassis.turnToPoint(-43, -51, 400, {.forwards = false}); 
        chassis.moveToPoint(-43, -51, 500, {.forwards = false, .maxSpeed = 40}); // 800
        delay(350); // 350
        closeClaw();
        lift_move(15);
        chassis.turnToPoint(-29, -47, 750, {.forwards = false});
        lift_move(210);
        chassis.moveToPoint(-29, -47, 700, {.forwards = false, .maxSpeed = 60}, false); // 750
        lift_move(160);
        openClaw();
        // chassis.turnToPoint(-30, 4, 500, {.forwards = false});
    // chassis.moveToPoint(-30, 4, 850, {.forwards = false, .maxSpeed = 40})
    // delay(450);
    // closeClaw();
    // lift_move(15);
    // chassis.turnToPoint(-16, 9, 750, {.forwards = false});
    // lift_move(210);
    // chassis.moveToPoint(-16, 9, 750, {.forwards = false, .maxSpeed = 60}, false);
    // lift_move(160);
    // // delay(400);
    // openClaw();

// RIGHT NEUTRAL GOAL
    // FOURTH AND FIFTH PIN
        chassis.moveToPoint(-42, -52, 500);
        lift_move(0);
        chassis.turnToPoint(-27, -27.5, 400, {.forwards = false}, false); // 500
        chassis.arcade(-127, 0);
        delay(350); // 350
        chassis.moveToPoint(-27, -27.5, 400, {.forwards = false, .maxSpeed = 40}); // 600
        delay(300); // 350
        closeClaw();
        lift_move(30);

// TOGGLE
    chassis.turnToPoint(0, -45, 500, {.forwards = false});
    chassis.moveToPoint(0, -45, 750, {.forwards = false}); // 1000
    // chassis.turnToPoint(0, -64, 500, {.forwards = false}, false);
    chassis.turnToHeading(0, 300); // 500
    back_reset(0, 0);
    chassis.moveToPoint(0, -64, 750, {.forwards = false, .minSpeed = 90});
    // chassis.arcade(100, 0);
    // delay(300);
    // chassis.moveToPoint(0, -64, 600, {.forwards = false, .minSpeed = 80});

// RIGHT NEUTRAL GOAL
    // FOURTH AND FIFTH PIN
        chassis.moveToPoint(0, -52, 600); // 750
        // chassis.turnToPoint(17, -45, 500, {.forwards = false});
        chassis.turnToHeading(270, 500);
        lift_move(160);
        chassis.moveToPoint(17, -52, 600, {.forwards = false}, false); // 750
        lift_move(70);
        openClaw();
}

void threePinBottom() {
// SETUP
    chassis.setPose(0, 0, 0);
    lift_move(160);
    lift_move(60);

// TOGGLE
    chassis.arcade(80, 0);
    delay(300);
    chassis.arcade(0, 0);
    delay(200);
    // lift_move(15);
    chassis.arcade(-127, 0);
    delay(400);
    chassis.arcade(80, 0);
    delay(300);
    chassis.arcade(0, 0);
    delay(200);
    // chassis.arcade(-100, 0);
    // delay(400);
    // chassis.arcade(0, 0);
    chassis.moveToPoint(0, -2, 750, {.forwards = false}, false);
    back_reset(0, 0);

// PIN #1
    // SCORING
        chassis.moveToPoint(0, -48, 750);
        chassis.turnToHeading(270, 500);
        chassis.moveToPoint(15.5, -48.5, 750, {.forwards = false, .maxSpeed = 60}, false);
        left_reset(0, 0);
        lift_move(8);
        delay(200);
        openClaw();
        delay(500);

// PIN #2
    // GRABBING
        chassis.moveToPoint(6, -48, 750);
        chassis.turnToPoint(21.5, -24.5, 500, {.forwards = false}, false); // 21, -25
        chassis.arcade(-127, 0);
        delay(300);
        chassis.moveToPoint(21.5, -24.5, 650, {.forwards = false, .maxSpeed = 40}, false);
        //delay(450);
        closeClaw();
    // SCORING
        chassis.turnToPoint(24, -46, 750, {.forwards = false});
        lift_move(160);
        chassis.moveToPoint(24, -46, 750, {.forwards = false, .maxSpeed = 60}, false);
        // back_reset(0, 0);
        lift_move(105);
        delay(200);
        openClaw();
        delay(200);

// PIN #3
    // GRABBING
        chassis.moveToPoint(24, -24, 750, {}, false);
        lift_move(0);
        chassis.turnToPoint(41.5, -42.5, 500, {.forwards = false}, false);
        chassis.arcade(-127, 0);
        delay(300);
        chassis.moveToPoint(41.5, -42.5, 650, {.forwards = false, .maxSpeed = 40}, false);
        // delay(450);
        closeClaw();
    // SCORING
        chassis.turnToPoint(28, -48, 750, {.forwards = false});
        lift_move(220);
        chassis.moveToPoint(28, -48, 750, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(180);
        delay(200);
        openClaw();
        delay(200);
}

void threePinRight() {
// SETUP
    chassis.setPose(0, 0, 0);
    lift_move(160);
    delay(200);
    lift_move(15);

// TOGGLE
    chassis.arcade(80, 0); //backwards
    delay(300);
    chassis.arcade(0, 0); //stop
    delay(200);
    chassis.arcade(-70, 0); //forwards
    delay(500);
    chassis.arcade(80, 0);
    delay(300);
    chassis.arcade(0, 0);
    delay(200);
    chassis.arcade(-70, 0);
    delay(500);
    chassis.arcade(0, 0);
    delay(200);
    chassis.moveToPoint(0, 12, 750, {.maxSpeed = 50}, false);
    chassis.waitUntilDone();

// PIN #1
    // SCORING
        chassis.turnToHeading(90, 500);
        chassis.waitUntilDone();
        chassis.arcade(-60, 0);
        delay(900);
        chassis.arcade(0, 0);
        delay(200);
        lift_move(60);
        delay(300);
        lift_move(-10);
        delay(200);
        openClaw();
        delay(500);

// PIN #2
    // GRABBING
        chassis.arcade(30, 0);
        delay(300);
        chassis.arcade(0, 0);
        delay(200);
        //chassis.turnToPoint(-21, -24.5, 500, {.forwards = false}, false); // 21, -25
        //chassis.arcade(-127, 0);
        //delay(300);
        //chassis.moveToPoint(-21, -24.5, 650, {.forwards = false, .maxSpeed = 40}, false);
        // delay(450);
        //closeClaw();
    // SCORING
        //chassis.turnToPoint(-24, -46, 750, {.forwards = false});
        //lift_move(140);
        //chassis.moveToPoint(-24, -46, 750, {.forwards = false, .maxSpeed = 60}, false);
        // back_reset(0, 0);
        //lift_move(100);
        //delay(200);
        //openClaw();
        //delay(200);

// PIN #3
    // GRABBING
        //chassis.moveToPoint(-24, -24, 750, {}, false);
        //lift_move(0);
        //chassis.turnToPoint(-41.5, -42.5, 500, {.forwards = false}, false);
        //chassis.arcade(-127, 0);
        //delay(300);
        //chassis.moveToPoint(-41.5, -42.5, 700, {.forwards = false, .maxSpeed = 40}, false);
        // delay(450);
        //closeClaw();
    // SCORING
        //chassis.turnToPoint(-28, -48, 750, {.forwards = false});
        //lift_move(220);
        //chassis.moveToPoint(-28, -48, 750, {.forwards = false, .maxSpeed = 60}, false);
        //lift_move(180);
        //delay(200);
        //openClaw();
        //delay(200);
}

void fivePinBottom() {
// SETUP
chassis.setPose(0, 0, 225);

// ALLIANCE GOAL
    // FIRST PIN
        lift_move(50);
        // chassis.moveToPoint(6.7, 6.7, 600, {.forwards = false, .maxSpeed = 80}, false); // 750
        chassis.moveToPoint(8.1, 8.1, 600, {.forwards = false, .maxSpeed = 80}, false);
        lift_move(0);
        openClaw();
        delay(200);
    // SECOND PIN
        chassis.moveToPoint(3.5, 3.5, 300); // 500
        // chassis.turnToPoint(6.5, 0.5, 500, {.forwards = false}); // -7
        chassis.turnToPoint(5, 1, 500, {.forwards = false});
        // chassis.moveToPoint(6.1, 0.5, 500, {.forwards = false, .maxSpeed = 80}); // 500
        chassis.moveToPoint(5, 1, 500, {.forwards = false, .maxSpeed = 80});
        lift_move(0);
        chassis.swingToHeading(357, DriveSide::LEFT, 650, {}, false); // 5, 900
        closeClaw();
        chassis.swingToHeading(225, DriveSide::LEFT, 750, {}); // 650
        lift_move(160);
        chassis.moveToPoint(7, 7, 750, {.forwards = false, .maxSpeed = 40}, false);
        // delay(100);
        lift_move(120);
        // delay(200)
        openClaw();
        delay(500);
        lift_move(0);
    // TOGGLE 
        chassis.swingToHeading(0, DriveSide::RIGHT, 1500, {}, false);
        chassis.arcade(-127, 0);
        delay(400);
        chassis.arcade(80, 0);
        delay(300);
        chassis.arcade(0, 0);
        delay(200);
        chassis.arcade(-127, 0);
        delay(500);
        chassis.arcade(0, 0);
        back_reset(0, 0);
        
// NEUTRAL GOAL
    // THIRD PIN
        chassis.moveToPoint(-3, -56, 500);
        chassis.turnToPoint(-22, -56, 500, {.forwards = false});
        chassis.moveToPoint(-22, -56, 750, {.forwards = false});
        chassis.swingToHeading(3, DriveSide::LEFT, 750, {}, false);
        closeClaw();
        delay(200);
        chassis.swingToHeading(135, DriveSide::LEFT, 750);
        lift_move(160);
        chassis.moveToPoint(-27, -55, 750, {.forwards = false, .maxSpeed = 40}, false);
        lift_move(140);
        openClaw();

//     // THIRD PIN
//         chassis.moveToPoint(-2, -3.2, 600); // 700
//         lift_move(0); // -5
//         chassis.turnToPoint(24, -3.2, 350, {.forwards = false});
//         chassis.moveToPoint(24, -3.2, 850, {.forwards = false}, false); // 850
//         // chassis.turnToHeading(100, 300, {}, false);
//         back_reset(0, 0); // reset x
//         right_reset(0, 0); // reset y
//         chassis.turnToPoint(44, -50, 400, {.forwards = false}); 
//         chassis.moveToPoint(44, -50, 500, {.forwards = false, .maxSpeed = 40}); // 800
//         delay(350); // 350
//         closeClaw();
//         // lift_move(15);
//         lift.move_absolute(105, 100); // 15 degrees
//         chassis.turnToPoint(29, -49, 750, {.forwards = false});
//         // lift_move(210);
//         lift.move_absolute(1470, 100); // 210 degrees
//         chassis.moveToPoint(29, -49, 700, {.forwards = false, .maxSpeed = 60}, false); // 750
//         lift_move(160);
//         openClaw();
//         left_reset(0, 0); // reset y
//         // chassis.turnToPoint(-30, 4, 500, {.forwards = false});
//         // chassis.moveToPoint(-30, 4, 850, {.forwards = false, .maxSpeed = 40})
//         // delay(450);
//         // closeClaw();
//         // lift_move(15);
//         // chassis.turnToPoint(-16, 9, 750, {.forwards = false});
//         // lift_move(210);
//         // chassis.moveToPoint(-16, 9, 750, {.forwards = false, .maxSpeed = 60}, false);
//         // lift_move(160);
//         // // delay(400);
//         // openClaw();

// // RIGHT NEUTRAL GOAL
//     // FOURTH AND FIFTH PIN
//         chassis.moveToPoint(42, -52, 500);
//         // lift_move(0);
//         lift.move_absolute(0, 100); // 0 degrees
//         chassis.turnToPoint(22.5, -24, 300, {.forwards = false}, false); // 500 
//         chassis.arcade(-127, 0);
//         delay(400); // 350
//         chassis.moveToPoint(22.5, -24, 400, {.forwards = false, .maxSpeed = 40}); // 400
//         delay(300); // 350
//         closeClaw();
//         // lift_move(30);
//         lift.move_absolute(210, 100); // 30 degrees

// // TOGGLE
//     chassis.turnToPoint(0, -45, 500, {.forwards = false});
//     chassis.moveToPoint(0, -45, 750, {.forwards = false, .minSpeed = 60, .earlyExitRange = 3}); // 1000
//     // chassis.turnToPoint(0, -64, 500, {.forwards = false}, false);
//     chassis.turnToHeading(0, 200, {}, false); // 500
//     back_reset(0, 0); // reset y
//     chassis.moveToPoint(-5, -64, 650, {.forwards = false, .minSpeed = 80}, false);
//     // back_reset(0, 0);
//     chassis.arcade(100, 0);
//     delay(250);
//     chassis.moveToPoint(0, -64, 600, {.forwards = false, .minSpeed = 80});

// // RIGHT NEUTRAL GOAL
//     // FOURTH AND FIFTH PIN
//         chassis.moveToPoint(0, -49, 600); // 750
//         // chassis.turnToPoint(17, -45, 500, {.forwards = false});
//         chassis.turnToHeading(90, 500);
//         // lift_move(160);
//         lift.move_absolute(1120, 100);
//         chassis.moveToPoint(-17, -49, 600, {.forwards = false, .minSpeed = 40}, false); // 750
//         // lift_move(70);
//         lift.move_absolute(490, 100);
//         openClaw();
}

void fivePinRight() {
// SETUP
chassis.setPose(0, 0, 135);

// ALLIANCE GOAL
    // FIRST PIN
        lift_move(50);
        // chassis.moveToPoint(6.7, 6.7, 600, {.forwards = false, .maxSpeed = 80}, false); // 750
        chassis.moveToPoint(-8.1, 8.1, 600, {.forwards = false, .maxSpeed = 80}, false);
        lift_move(0);
        openClaw();
        delay(200);
    // SECOND PIN
        chassis.moveToPoint(-3.5, 3.5, 300); // 500
        // chassis.turnToPoint(6.5, 0.5, 500, {.forwards = false}); // -7
        chassis.turnToPoint(-5, 1, 500, {.forwards = false});
        // chassis.moveToPoint(6.1, 0.5, 500, {.forwards = false, .maxSpeed = 80}); // 500
        chassis.moveToPoint(-5, 1, 500, {.forwards = false, .maxSpeed = 80});
        lift_move(0);
        chassis.swingToHeading(3, DriveSide::LEFT, 650, {}, false); // 5, 900
        closeClaw();
        chassis.swingToHeading(135, DriveSide::LEFT, 750, {}); // 650
        lift_move(160);
        chassis.moveToPoint(-7, 7, 750, {.forwards = false, .maxSpeed = 40}, false);
        // delay(100);
        lift_move(120);
        // delay(200)
        openClaw();
        delay(500);
        lift_move(0);
    // TOGGLE 
        chassis.swingToHeading(0, DriveSide::RIGHT, 1500, {}, false);
        chassis.arcade(-127, 0);
        delay(400);
        chassis.arcade(80, 0);
        delay(300);
        chassis.arcade(0, 0);
        delay(200);
        chassis.arcade(-127, 0);
        delay(500);
        chassis.arcade(0, 0);
        back_reset(0, 0);
        
// NEUTRAL GOAL
    // THIRD PIN
        chassis.moveToPoint(-3, -56, 500);
        chassis.turnToPoint(-22, -56, 500, {.forwards = false});
        chassis.moveToPoint(-22, -56, 750, {.forwards = false});
        chassis.swingToHeading(357, DriveSide::RIGHT, 750, {}, false);
        closeClaw();
        delay(200);
        chassis.swingToHeading(225, DriveSide::RIGHT, 750);
        lift_move(160);
        chassis.moveToPoint(-27, -55, 750, {.forwards = false, .maxSpeed = 40}, false);
        lift_move(140);
        openClaw();
//     // THIRD PIN
//         chassis.moveToPoint(2, -3.2, 600); // 700
//         lift_move(0); // -5
//         chassis.turnToPoint(-24, -3.2, 350, {.forwards = false});
//         chassis.moveToPoint(-24, -3.2, 850, {.forwards = false}, false); // 850
//         // chassis.turnToHeading(100, 300, {}, false);
//         back_reset(0, 0); // reset x
//         right_reset(0, 0); // reset y
//         chassis.turnToPoint(-44, -50, 400, {.forwards = false}); 
//         chassis.moveToPoint(-44, -50, 500, {.forwards = false, .maxSpeed = 40}); // 800
//         delay(350); // 350
//         closeClaw();
//         // lift_move(15);
//         lift.move_absolute(105, 100); // 15 degrees
//         chassis.turnToPoint(-29, -49, 750, {.forwards = false});
//         // lift_move(210);
//         lift.move_absolute(1470, 100); // 210 degrees
//         chassis.moveToPoint(-29, -49, 700, {.forwards = false, .maxSpeed = 60}, false); // 750
//         lift_move(160);
//         openClaw();
//         left_reset(0, 0); // reset y
//         // chassis.turnToPoint(-30, 4, 500, {.forwards = false});
//         // chassis.moveToPoint(-30, 4, 850, {.forwards = false, .maxSpeed = 40})
//         // delay(450);
//         // closeClaw();
//         // lift_move(15);
//         // chassis.turnToPoint(-16, 9, 750, {.forwards = false});
//         // lift_move(210);
//         // chassis.moveToPoint(-16, 9, 750, {.forwards = false, .maxSpeed = 60}, false);
//         // lift_move(160);
//         // // delay(400);
//         // openClaw();

// // RIGHT NEUTRAL GOAL
//     // FOURTH AND FIFTH PIN
//         chassis.moveToPoint(-42, -52, 500);
//         // lift_move(0);
//         lift.move_absolute(0, 100); // 0 degrees
//         chassis.turnToPoint(-22.5, -24, 300, {.forwards = false}, false); // 500 
//         chassis.arcade(-127, 0);
//         delay(400); // 350
//         chassis.moveToPoint(-22.5, -24, 400, {.forwards = false, .maxSpeed = 40}); // 400
//         delay(300); // 350
//         closeClaw();
//         // lift_move(30);
//         lift.move_absolute(210, 100); // 30 degrees

// // TOGGLE
//     chassis.turnToPoint(0, -45, 500, {.forwards = false});
//     chassis.moveToPoint(0, -45, 750, {.forwards = false, .minSpeed = 60, .earlyExitRange = 3}); // 1000
//     // chassis.turnToPoint(0, -64, 500, {.forwards = false}, false);
//     chassis.turnToHeading(0, 200, {}, false); // 500
//     back_reset(0, 0); // reset y
//     chassis.moveToPoint(5, -64, 650, {.forwards = false, .minSpeed = 80}, false);
//     // back_reset(0, 0);
//     chassis.arcade(100, 0);
//     delay(250);
//     chassis.moveToPoint(0, -64, 600, {.forwards = false, .minSpeed = 80});

// // RIGHT NEUTRAL GOAL
//     // FOURTH AND FIFTH PIN
//         chassis.moveToPoint(0, -49, 600); // 750
//         // chassis.turnToPoint(17, -45, 500, {.forwards = false});
//         chassis.turnToHeading(270, 500);
//         // lift_move(160);
//         lift.move_absolute(1120, 100);
//         chassis.moveToPoint(17, -49, 600, {.forwards = false, .minSpeed = 40}, false); // 750
//         // lift_move(70);
//         lift.move_absolute(490, 100);
//         openClaw();
}

void skills() {
// SETUP
    chassis.setPose(0, 0, 0);
    lift_move(160);
    lift_move(60);

// TOGGLE
    chassis.arcade(80, 0);
    delay(300);
    chassis.arcade(0, 0);
    delay(200);
    chassis.arcade(-127, 0);
    delay(400);
    chassis.arcade(80, 0);
    delay(300);
    chassis.arcade(0, 0);
    delay(200);
    chassis.arcade(-100, 0);
    delay(400);
    chassis.arcade(0, 0);
    back_reset(0, 0);

// PRELOAD
    chassis.moveToPoint(0, -48, 750);
    chassis.turnToHeading(270, 500);
    chassis.moveToPoint(18, -48, 750, {.forwards = false, .maxSpeed = 60}, false);
    lift_move(0);
    openClaw();
    delay(500);

// PIN #1
    // MATCH LOAD
        chassis.moveToPoint(0, -48, 750);
        chassis.turnToPoint(28, -28, 500, {.forwards = false});
        chassis.moveToPoint(28, -28, 750, {.forwards = false});
        chassis.turnToPoint(60, -48, 500, {.forwards = false});
        chassis.moveToPoint(60, -48, 1500, {.forwards = false}, false);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1500);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(140);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(100);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PIN #2
    // MATCH LOAD
        chassis.moveToPoint(62, -48, 1500);
        lift_move(0);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1000);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(220);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(180);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PIN #3
    // MATCH LOAD
        chassis.moveToPoint(62, -48, 1500);
        lift_move(0);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1000);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(300);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(260);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PIN #4
    // MATCH LOAD
        chassis.moveToPoint(62, -48, 1500);
        lift_move(0);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1000);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(380);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(340);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PIN #5
    // MATCH LOAD
        chassis.moveToPoint(62, -48, 1500);
        lift_move(0);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1000);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(460);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(420);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PIN #6
    // MATCH LOAD
        chassis.moveToPoint(62, -48, 1500);
        lift_move(0);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1000);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(540);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(500);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PIN #7
    // MATCH LOAD
        chassis.moveToPoint(62, -48, 1500);
        lift_move(0);
        chassis.turnToHeading(0, 500, {.minSpeed = 80}, false);
        right_reset(0, 0);
        chassis.moveToPoint(60, -60, 1500, {.forwards = false, .maxSpeed = 40}, false);
        closeClaw();
    // SCORING
        chassis.moveToPoint(60, -48, 1000);
        lift_move(10);
        chassis.turnToPoint(28, -48, 500, {.forwards = false});
        lift_move(620);
        chassis.moveToPoint(28, -48, 1500, {.forwards = false, .maxSpeed = 60}, false);
        lift_move(580);
        openClaw();
        front_reset(0, 0);
        right_reset(0, 0);

// PARK
    chassis.moveToPoint(62, -48, 1000);
    lift_move(0);
    chassis.turnToPoint(0, 0, 500, {.forwards = false});
    chassis.moveToPoint(0, 0, 5000, {.forwards = false});
}