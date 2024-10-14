#pragma once
#include "JAR-Template/drive.h"

class Drive;

extern Drive chassis;

void default_constants();

void auton_pos_1();
void turn_test();
void six_point_auton();
void full_test();
void odom_test();
void tank_odom_test();
void holonomic_odom_test();
void intake_ring_in();
void intake_ring_out();
void intake_stop();
void chain_ring_up();
void chain_ring_down();
void chain_stop();
void hook_in();
void hook_out();
void bouncing_intake_up();
void bouncing_intake_down();
void hook_control();
void set_drive_velocity();
void velocity_variable();

