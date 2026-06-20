#pragma once
#include "pros/misc.hpp"

extern pros::Controller controller;

extern void driveControls();
extern void pneumaticControls();
extern void intakeControls();

extern int leftY, rightX;