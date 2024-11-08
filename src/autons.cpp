#include "vex.h"

void set_drive_velocity(double velocity_variable)
{
// chassis.drive_with_voltage(6, 6);
// LeftMiddle.setVelocity(velocity_variable, pct);
// LeftBack.setVelocity(velocity_variable, pct);
// LeftFront.setVelocity(velocity_variable, pct);
// RightMiddle.setVelocity(velocity_variable, pct);
// RightBack.setVelocity(velocity_variable, pct);
// RightFront.setVelocity(velocity_variable, pct);
}

void intake_ring_in() {
IntakeMotor.setVelocity(90, percent);
IntakeMotor.spin(reverse);
}


void intake_ring_out(){
IntakeMotor.setVelocity(90, percent);
IntakeMotor.spin(forward);

}

void intake_stop() {
IntakeMotor.setBrake(coast);
IntakeMotor.stop();
}

void chain_stop() {
ChainMotor.setBrake(coast);
ChainMotor.stop();
}

void chain_ring_up() {
ChainMotor.setVelocity(90,percent);
ChainMotor.spin(forward);
}

void chain_ring_down() {
ChainMotor.setVelocity(90,percent);
ChainMotor.spin(reverse);
}

void hook_in() {
HookPiston.set(false);
}

void hook_out() {
  HookPiston.set(true);
}

void bouncing_intake_up() {
  BouncingIntakePiston.set(true);
}

void bouncing_intake_down() {
  BouncingIntakePiston.set(false);

}
void hook_control()  {
    Brain.Screen.printAt(5, 140, " HOOK %b ", hook_piston_out);

  if (hook_piston_out == true)
  {
    HookPiston.set(false);
    hook_piston_out = false;
  } else {
    HookPiston.set(true);
    hook_piston_out = true;
  }
  
  
  
}
 


/**
 * Resets the constants for auton movement.
 * Modify these to change the default behavior of functions like
 * drive_distance(). For explanations of the difference between
 * drive, heading, turning, and swinging, as well as the PID and
 * exit conditions, check the docs.
 */

void default_constants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.set_drive_constants(10, 1.5, 0, 10, 0);
  chassis.set_heading_constants(6, .4, 0, 1, 0);
  chassis.set_turn_constants(12, .4, .03, 3, 15);
  chassis.set_swing_constants(12, .3, .001, 2, 15);

  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1.5, 300, 5000);
  chassis.set_turn_exit_conditions(1, 300, 3000);
  chassis.set_swing_exit_conditions(1, 300, 3000);
}

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 10;
  chassis.drive_max_voltage = 8;
  chassis.drive_settle_error = 3;
  chassis.boomerang_lead = .5;
  chassis.drive_min_voltage = 0;
}

void preload_mogo_left_side () {
  set_drive_velocity(60);
  hook_out();
  chassis.drive_distance(-8);
  chassis.turn_to_angle(330);
  wait(0.1,seconds);
  chassis.drive_distance(-11);
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  hook_in(); //hook in
  wait(0.3,seconds);
// Shove ring on the stake
  chain_ring_up();
  // wait(2,seconds);
  // chain_stop();
}
void preload_mogo_right_side () {
  set_drive_velocity(60);
  hook_out();
  chassis.drive_distance(-8);
  chassis.turn_to_angle(30);
  wait(0.1,seconds);
  chassis.drive_distance(-11);
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  hook_in(); //hook in
  wait(0.3,seconds);
// Shove ring on the stake
  chain_ring_up();
  //wait(2,seconds);
  //chain_stop();
}


void four_point_auton_left(){ //Slot 7
  preload_mogo_left_side();
//Pick up ring 2
  chassis.drive_distance(-3);
  chassis.turn_to_angle(90);
  bouncing_intake_up();
  intake_ring_out();
  chassis.drive_distance(24);
  chassis.drive_distance(-10);
  bouncing_intake_down();
  intake_ring_in();
  chassis.drive_distance(15);
  wait(1,seconds);
  chain_ring_up();
  wait(1.5,seconds);
  chassis.drive_distance(-27);
  chain_stop();
  intake_stop();
  hook_out();

  //take stake out
  //Touch central structure
  chassis.turn_to_angle(45);
  chassis.drive_distance(-15);
  hook_out(); //hook out
  wait(0.5,seconds);
  //hook_out()
  chassis.drive_stop(coast);
  
}

void pickup_bottom_ring_stack() {
  bouncing_intake_up();
  intake_ring_out();
  chassis.drive_distance(24);
  chain_stop();
  chassis.drive_distance(-5);
  bouncing_intake_down();
  intake_ring_in();
  chassis.drive_distance(9);
  wait(0.7,seconds);
  intake_stop();
}

// shove 2 rings on mogo
void four_point_auton_right(){ //Slot 7
   preload_mogo_right_side();
 //Go towards  ring 2
  chassis.drive_distance(-3);
  chassis.turn_to_angle(270);
  pickup_bottom_ring_stack();
  chain_ring_up();
  wait(1.5,seconds);
  chassis.drive_distance(-27);
  chain_stop();
  intake_stop();
  hook_out();

  //take stake out
  //Touch central structure
  chassis.turn_to_angle(315);
  chassis.drive_distance(-15);
  hook_out(); //hook out
  wait(0.5,seconds);
  //hook_out()
  chassis.drive_stop(coast);
  
}
void score_ring_mogo(){
  hook_in(); //hook in
  wait(0.3,seconds);
// Shove ring on the stake
  intake_ring_out();
  wait(0.4,seconds);
  intake_ring_in();
  chain_ring_up();
  chassis.drive_distance(7);
  wait(0.8,seconds);
  chain_stop();
}

void six_point_two_mogo_right() { // slot 6
  Controller.Screen.print("sixpoint");
  preload_mogo_right_side(); //first ring done
  chassis.drive_distance(-3);
  chassis.turn_to_angle(270);
  //hook_out();
  pickup_bottom_ring_stack(); //get 2nd ring
  chassis.drive_distance(-22);
  hook_out();
  chassis.drive_distance(4);
  chassis.turn_to_angle(30);
  wait(0.1, seconds);
  chassis.drive_distance(-7.5);  
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  score_ring_mogo(); //score 2nd ring on 2nd mogo
  hook_out(); 
}

void six_point_two_mogo_left() { // slot 6
  Controller.Screen.print("sixpoint");
  preload_mogo_left_side(); //first ring done
  chassis.drive_distance(-1);
  chassis.turn_to_angle(90);
  //hook_out();
  pickup_bottom_ring_stack(); //get 2nd ring
  chassis.drive_distance(-23);
  hook_out();
  chassis.drive_distance(4);
  chassis.turn_to_angle(330);
  wait(0.1, seconds);
  chassis.drive_distance(-7.5);  
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  score_ring_mogo(); //score 2nd ring on 2nd mogo
  hook_out(); 
}

void three_point_auton_left(){ 
  set_drive_velocity(60);
  hook_out();
  chassis.drive_distance(-8);
  chassis.turn_to_angle(330);
  wait(0.1,seconds);
  chassis.drive_distance(-16);
  set_drive_velocity(30);
  chassis.drive_distance(-5);
  hook_in(); //hook in
  wait(0.5,seconds);
// Shove ring on the stake
  chain_ring_up();
  wait(2,seconds);
  chain_stop();
  hook_out();

  //take stake out
  //Touch central structure
  chassis.turn_to_angle(45);
  chassis.drive_distance(-15);
  hook_out(); //hook out
  wait(0.5,seconds);
  //hook_out()
  chassis.drive_stop(coast);
  
}

/**
 * The expected behavior is to return to the start angle, after making a complete turn.
 * This will be used for blue only.
 */
void six_point_auton_right(){  //slot 3
//Facing the field, this code runs on the right side. It scores 2 rings on 2 stakes. 
//Preload is in the chain
  //Facing the field, this code runs on the left side. It scores 2 rings on 2 stakes. 
//Preload is in the chain
bouncing_intake_up(); 
intake_ring_in();
chassis.drive_distance(11, chassis.get_absolute_heading(), 3, 12);
wait(0.4,seconds);
bouncing_intake_down();
set_drive_velocity(30);
chassis.drive_distance(-9);
//Top 1st ring is in intake
set_drive_velocity(90);
intake_stop();
chassis.drive_distance(15.5);//used to be 15
wait(0.2,seconds);
chassis.turn_to_angle(47);//changed to angle 47 from 45
chassis.drive_distance(-10.7);
//Go in front of alliance stake
chain_ring_up();
wait(1.25,seconds);
chain_stop();
chassis.drive_distance(1);
//Outtaked into the stake
chassis.turn_to_angle(260);
hook_out(); 
chassis.drive_distance(-21);
//chassis.turn_to_angle(120);
chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
wait(0.1,seconds);
hook_in(); 
//grab the mobile stake
chain_ring_up();
intake_ring_in();
wait(2.5,seconds);
hook_out(); 
chain_stop();
chassis.drive_distance(4);
chassis.turn_to_angle(205);
chassis.drive_distance(-15);
//Put ring on stake and let go of stake
}

 //This is for red only
void six_point_auton_left(){ //slot 4
  //Facing the field, this code runs on the left side. It scores 2 rings on 2 stakes. 
//Preload is in the chain
bouncing_intake_up(); 
intake_ring_in();
chassis.drive_distance(11, chassis.get_absolute_heading(), 3, 12);
wait(0.4,seconds);
set_drive_velocity(90);
wait(0.1,seconds);
bouncing_intake_down();
set_drive_velocity(30);
chassis.drive_distance(-9);
//Top 1st ring is in intake
set_drive_velocity(90);
intake_stop();
chassis.drive_distance(15.5);//used to be 15
wait(0.2,seconds);
chassis.turn_to_angle(313);//May need to change to 315        
chassis.drive_distance(-10.7);
//Go in front of alliance stake
chain_ring_up();
wait(1.25,seconds);
chain_stop();
chassis.drive_distance(1);
//Outtaked into the stake
chassis.turn_to_angle(100);
hook_out(); 
chassis.drive_distance(-21);
//chassis.turn_to_angle(120);
chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
wait(0.1,seconds);
hook_in();  
//grab the mobile stake
chain_ring_up();
intake_ring_in();
wait(2.5,seconds);
hook_out(); 
chain_stop();
chassis.drive_distance(4);
chassis.turn_to_angle(155);
chassis.drive_distance(-15);
//Put ring on stake and let go of stake
}

/**
 * A little of this, a little of that; it should end roughly where it started.
 */

void old_skills(){ //Slot 2
  Controller.Screen.print("skills");
  set_drive_velocity(80);
  chain_ring_up();
  wait(1.5,seconds);
  chain_stop();
  //Preload scored on alliance stake
  chassis.drive_distance(11.5);
  chassis.turn_to_angle(90);
  hook_out();  
  chassis.drive_distance(-10);
  chain_ring_down(); //To keep the mogo in correct position
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  //Grabbed onto 1st mogo
  chassis.drive_distance(-4);
  chassis.turn_to_angle(0);
  chain_ring_up();
  intake_ring_in();
  chassis.drive_distance(22);
  //Picked up 1st ring 
  chassis.drive_distance(2);
  wait(0.5,seconds);
  chassis.turn_to_angle(270);
  chassis.drive_distance(29);
  wait(1, seconds);
  //Picked 2st red ring, now scoring onto mogo
  chassis.drive_distance(-4);
  chassis.turn_to_angle(180);
  chassis.drive_distance(28);
  wait(0.5, seconds);
  chassis.drive_distance(7);
  wait(0.5, seconds);
  //Picked up 3rd and 4th ring, waiting to score them
  chassis.drive_distance(-5);
  chassis.turn_to_angle(270);
  chassis.drive_distance(4);
  // wait(1,seconds);
  // chassis.drive_distance(-6);
  // wait(2,seconds);
  //skipped picked up 5th ring, not waiting to score it
  chassis.turn_to_angle(42);
  chassis.drive_distance(-10);
  chain_stop();
  intake_stop();
  chain_ring_down();
  wait(0.3,seconds);
  chain_stop();
  ChainMotor.stop();
  hook_out();
  wait(0.2,seconds);
  //realeased  1st stake into corner with 5 rings
  
  
  chassis.drive_distance(8);
  chassis.turn_to_angle(-90);
  hook_out();
  intake_ring_in();
  chain_ring_up();
  chassis.drive_distance(-60); //used to be 60
  chassis.drive_distance(-12, chassis.get_absolute_heading(), 3, 12);//3rd parameter used to be 4
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  //Grabbed onto 2nd mogo
  
  
  //Reverse code of the 1st corner:
  chassis.drive_distance(-4);
  chassis.turn_to_angle(0);
  chain_ring_up();
  intake_ring_in();
  chassis.drive_distance(22);
  //Picked up 1st ring 
  chassis.drive_distance(2);
  wait(0.5,seconds);
  chassis.turn_to_angle(90);
  chassis.drive_distance(29);
  wait(1, seconds);
  //Picked 2st red ring, now scoring onto mogo
  chassis.drive_distance(-4);
  chassis.turn_to_angle(180);
  chassis.drive_distance(28);
  wait(0.5, seconds);
  chassis.drive_distance(7);
  wait(0.5, seconds);
  //Picked up 3rd and 4th ring, waiting to score them
  chassis.drive_distance(-5);
  chassis.turn_to_angle(90);
  chassis.drive_distance(4);
  // wait(1,seconds);
  // chassis.drive_distance(-6);
  // wait(2,seconds);
  //Picked up 5th ring, waiting to score it
  chassis.turn_to_angle(317);
  chassis.drive_distance(-10);
  chain_stop();
  intake_stop();
  chain_ring_down();
  wait(0.3,seconds);
  chain_stop();
  ChainMotor.stop();
  hook_out();
  wait(0.2,seconds);


  //Go to pick up mogo with blue ring 
  chassis.drive_distance(20);
  chassis.turn_to_angle(0);
  chassis.drive_distance(60);
  intake_ring_in();
  chassis.drive_distance(10);
  chassis.turn_to_angle(150);
  intake_stop();
  chassis.drive_distance(-22);
  hook_out();
  chassis.turn_to_angle(90);
  chassis.drive_distance(-24);
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  intake_ring_out();
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  intake_stop();
  intake_ring_in();
  chain_ring_up();

  //Push 3rd mogo into corner
  chassis.drive_distance(5);
  chassis.turn_to_angle(240);
  chassis.drive_distance(-45);
  chassis.turn_to_angle(225);
  chassis.drive_distance(-4);
  hook_out();
  wait(0.2,seconds);
  
  //Grab 4th mogo
  hook_out();
  chassis.drive_distance(25);
  chassis.turn_to_angle(90);
  chassis.drive_distance(-5);
  chassis.drive_distance(-5, chassis.get_absolute_heading(), 3, 12);
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  intake_ring_in();
  chain_ring_up();
  chassis.turn_to_angle(100);
  chassis.drive_distance(-60);
  hook_out();
  




}



void skills_117(){ //Slot 2
  Controller.Screen.print("skills");
  set_drive_velocity(80);
  chain_ring_up();
  wait(1.5,seconds);
  chain_stop();
  //Preload scored on alliance stake
  chassis.drive_distance(11.5);
  chassis.turn_to_angle(90);
  hook_out();  
  chassis.drive_distance(-10);
  chain_ring_down(); //To keep the mogo in correct position
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  //Grabbed onto 1st mogo
  chassis.drive_distance(-4);
  chassis.turn_to_angle(0);
  chain_ring_up();
  intake_ring_in();
  chassis.drive_distance(22);
  //Picked up 1st ring 
  chassis.drive_distance(2);
  wait(0.5,seconds);
  chassis.turn_to_angle(270);
  chassis.drive_distance(29);
  wait(1, seconds);
  //Picked 2st red ring, now scoring onto mogo
  chassis.drive_distance(-4);
  chassis.turn_to_angle(180);
  chassis.drive_distance(28);
  wait(0.5, seconds);
  chassis.drive_distance(7);
  wait(0.5, seconds);
  //Picked up 3rd and 4th ring, waiting to score them
  chassis.drive_distance(-5);
  chassis.turn_to_angle(270);
  chassis.drive_distance(4);
  // wait(1,seconds);
  // chassis.drive_distance(-6);
  // wait(2,seconds);
  //skipped picked up 5th ring, not waiting to score it
  chassis.turn_to_angle(42);
  chassis.drive_distance(-10);
  chain_stop();
  intake_stop();
  chain_ring_down();
  wait(0.3,seconds);
  chain_stop();
  ChainMotor.stop();
  hook_out();
  wait(0.2,seconds);
  //realeased  1st stake into corner with 5 rings
  
  
  chassis.drive_distance(8);
  chassis.turn_to_angle(-90);
  hook_out();
  intake_ring_in();
  chain_ring_up();
  chassis.drive_distance(-55); //used to be 60
  chassis.drive_distance(-17, chassis.get_absolute_heading(), 3, 12);//3rd parameter used to be 4
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  //Grabbed onto 2nd mogo
  
  
  //Reverse code of the 1st corner:
  chassis.drive_distance(-1); //Previously was -4
  chassis.turn_to_angle(0);
  chain_ring_up();
  intake_ring_in();
  chassis.drive_distance(22);
  //Picked up 1st ring 
  chassis.drive_distance(2);
  wait(0.5,seconds);
  chassis.turn_to_angle(90);
  chassis.drive_distance(29);
  wait(1, seconds);
  //Picked 2st red ring, now scoring onto mogo
  chassis.drive_distance(-4);
  chassis.turn_to_angle(180);
  chassis.drive_distance(28);
  wait(0.5, seconds);
  chassis.drive_distance(7);
  wait(0.5, seconds);
  //Picked up 3rd and 4th ring, waiting to score them
  chassis.drive_distance(-5);
  chassis.turn_to_angle(90);
  chassis.drive_distance(4);
  // wait(1,seconds);
  // chassis.drive_distance(-6);
  // wait(2,seconds);
  //Picked up 5th ring, waiting to score it
  chassis.turn_to_angle(317);
  chassis.drive_distance(-10);
  chain_stop();
  intake_stop();
  chain_ring_down();
  wait(0.3,seconds);
  chain_stop();
  ChainMotor.stop();
  hook_out();
  wait(0.2,seconds);


  //Go to pick up mogo with blue ring 
  chassis.drive_distance(20);
  chassis.turn_to_angle(0);
  chassis.drive_distance(60);
  intake_ring_in();
  chassis.drive_distance(10);
  chassis.turn_to_angle(150);
  intake_stop();
  chassis.drive_distance(-22);
  hook_out();
  chassis.turn_to_angle(90);
  chassis.drive_distance(-24);
  chassis.drive_distance(-10, chassis.get_absolute_heading(), 3, 12);
  intake_ring_out();
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  intake_stop();
  intake_ring_in();
  chain_ring_up();

  //Push 3rd mogo into corner
  chassis.drive_distance(5);
  chassis.turn_to_angle(240);
  chassis.drive_distance(-45);
  chassis.turn_to_angle(225);
  chassis.drive_distance(-4);
  hook_out();
  wait(0.2,seconds);
  
  //Grab 4th mogo
  hook_out();
  chassis.drive_distance(25);
  chassis.turn_to_angle(90);
  chassis.drive_distance(-5);
  chassis.drive_distance(-5, chassis.get_absolute_heading(), 3, 12);
  wait(0.2,seconds);
  hook_in();
  wait(0.2,seconds);
  intake_ring_in();
  chain_ring_up();
  chassis.turn_to_angle(100);
  chassis.drive_distance(-60);
  hook_out();
  




}

/**
 * Doesn't drive the robot, but just prints coordinates to the Brain screen 
 * so you can check if they are accurate to life. Push the robot around and
 * see if the coordinates increase like you'd expect.
 */

void three_point_auton_right(){ 
  set_drive_velocity(60);
  hook_out();
  chassis.drive_distance(-8);
  chassis.turn_to_angle(30);
  wait(0.1,seconds);
  chassis.drive_distance(-16);
  set_drive_velocity(30);
  chassis.drive_distance(-5);
  hook_in(); //hook in
  wait(0.5,seconds);
// Shove ring on the stake
  chain_ring_up();
  wait(2,seconds);
  chain_stop();
  hook_out();

  //take stake out
  //Touch central structure
  chassis.turn_to_angle(315);
  chassis.drive_distance(-15);
  hook_out(); //hook out
  wait(0.5,seconds);
  //hook_out()
  chassis.drive_stop(coast);
  
}

/**
 * Should end in the same place it began, but the second movement
 * will be curved while the first is straight.
 */

void tank_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.turn_to_point(24, 24);
  chassis.drive_to_point(24,24);
  chassis.drive_to_point(0,0);
  chassis.turn_to_angle(0);
}

/**
 * Drives in a square while making a full turn in the process. Should
 * end where it started.
 */

void holonomic_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.holonomic_drive_to_pose(0, 18, 90);
  chassis.holonomic_drive_to_pose(18, 0, 180);
  chassis.holonomic_drive_to_pose(0, 18, 270);
  chassis.holonomic_drive_to_pose(0, 0, 0);
}