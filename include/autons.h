#pragma once
#include "JAR-Template/drive.h"

class Drive;

extern Drive chassis;
extern bool isHookOut;
extern bool isSweeperOut;
extern bool isBouncingIntakeDown;
extern bool isArmMovingDown;
extern bool isArmMovingUp;

extern const float skills_turn_settle_time;
extern const float skills_turn_timeout;

void default_constants();
void odom_constants();

void three_point_auton_left();
void six_point_auton_right();
void six_point_auton_left();
void skills();
void skills_corner_1();
void skills_corner_2();
void skills_corner_3();
void skills_corner_4();
void skills_corner_1_red();
void skills_corner_2_red();
void skills_corner_3_red();
void skills_corner_4_red();
void skills_corner_1_blue();
void skills_corner_2_blue();
void skills_corner_3_blue();
void skills_corner_4_blue();
void three_point_auton_right();
void tank_odom_test();
void holonomic_odom_test();
void intake_ring_in();
void intake_ring_out();
void intake_stop();
void chain_ring_up();
void chain_ring_down();
void chain_stop();
void hook_toggle();
void bouncing_intake_toggle();
void sweeper_toggle();
void arm_down_toggle();
void arm_up_toggle();
void arm_down();
void arm_up();
void arm_stop();
void hook_in();
void hook_out();
void bouncing_intake_up();
void bouncing_intake_down();
void hook_control();
void set_drive_velocity(double velocity_variable);
void velocity_variable();
void four_point_auton_left();
void four_point_auton_right();
void preload_mogo_left_side();
void preload_mogo_right_side();
void six_point_two_mogo_right();
void six_point_two_mogo_left();
void goal_rush_red();
void goal_rush_blue();
void one_stake_red();
void one_stake_blue();
void sweeper_up();
void sweeper_down();
void arm_to_rest();
void arm_to_pickup();
void arm_to_score();
void drive_short_distance(double short_distance);
void drive_long_distance(double long_distance);
void fast_turn(int angle);
int hook_out_on_blue_ring();