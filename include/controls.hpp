#pragma once // tells the filer that everything is supposed to be declared once
#include "pros/misc.hpp"
// declare functions/variables here after defining them
// extern means they're defined in a different file
extern pros::Controller controller;

extern void driveControls();
extern void liftControls();
extern void clawControls();
extern void intakeControls();
extern void macros();

extern int leftY, rightX;