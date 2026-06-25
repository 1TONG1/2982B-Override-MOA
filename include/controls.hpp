#pragma once
#include "pros/misc.hpp"

extern pros::Controller controller;

extern void driveControls();
extern void liftControls();
extern void clawControls();
extern void intakeControls();
extern void macros();

extern int leftY, rightX;