#include "vex.h"

void set_drive_velocity(int velocity_variable)
{
LeftMiddle.setVelocity(velocity_variable, percent);
LeftBack.setVelocity(velocity_variable, percent);
LeftFront.setVelocity(velocity_variable, percent);
RightMiddle.setVelocity(velocity_variable, percent);
RightBack.setVelocity(velocity_variable, percent);
RightFront.setVelocity(velocity_variable, percent);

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




void four_point_auton_left(){ //Slot 7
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

// shoves 2 rings on a single mobile stake
void four_point_auton_right(){ //Slot 8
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
//Pick up ring 2
  chassis.drive_distance(-3);
  chassis.turn_to_angle(270);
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
  chassis.turn_to_angle(315);
  chassis.drive_distance(-15);
  hook_out(); //hook out
  wait(0.5,seconds);
  //hook_out()
  chassis.drive_stop(coast);
  
}

void three_point_auton_left(){ //Slot 5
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
chassis.drive_distance(11);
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
chassis.drive_distance(10);
//Outtaked into the stake
chassis.turn_to_angle(270);
hook_out(); 
chassis.drive_distance(-24);
set_drive_velocity(10);
//chassis.turn_to_angle(120);
chassis.drive_distance(-5);
wait(0.1,seconds);
hook_in(); 
//grab the mobile stake
chain_ring_up();
intake_ring_in();
wait(2.5,seconds);
hook_out(); 
chain_stop();
chassis.drive_distance(4);
chassis.turn_to_angle(180);
chassis.drive_distance(-10);
//Put ring on stake and let go of stake
}

 //This is for red only
void six_point_auton_left(){ //slot 4
  //Facing the field, this code runs on the left side. It scores 2 rings on 2 stakes. 
//Preload is in the chain
bouncing_intake_up(); 
intake_ring_in();
chassis.drive_distance(5);
set_drive_velocity(5);
chassis.drive_distance(6);
wait(0.3,seconds);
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
chassis.turn_to_angle(315);//May need to change left swing to right. Flipped the angles.          
chassis.drive_distance(-10.7);
//Go in front of alliance stake
chain_ring_up();
wait(1.25,seconds);
chain_stop();
chassis.drive_distance(10);
//Outtaked into the stake
chassis.turn_to_angle(90);
hook_out(); 
chassis.drive_distance(-24);
set_drive_velocity(10);
//chassis.turn_to_angle(120);
chassis.drive_distance(-5);
wait(0.1,seconds);
hook_in(); 
//grab the mobile stake
chain_ring_up();
intake_ring_in();
wait(2.5,seconds);
hook_out(); 
chain_stop();
chassis.drive_distance(4);
chassis.turn_to_angle(180);
chassis.drive_distance(-10);
//Put ring on stake and let go of stake
}

/**
 * A little of this, a little of that; it should end roughly where it started.
 */

void skills(){ //Slot 2
  set_drive_velocity(80);
  chain_ring_up();
  wait(2,seconds);
  chain_stop();
  //Preload scored on alliance stake
  chassis.drive_distance(21.5);
  chassis.turn_to_angle(65);
  hook_out();
  chassis.drive_distance(-18);
  set_drive_velocity(30);
  chassis.turn_to_angle(30);
  chassis.drive_distance(-2);
  hook_in();
  wait(0.2,seconds);
  //Grabbed onto 1st mogo
  set_drive_velocity(80);
  chassis.turn_to_angle(269);
  intake_ring_in();
  chain_ring_up();
  chassis.drive_distance(22);
  set_drive_velocity(50);
  chassis.drive_distance(6);
  wait(1,seconds);
  //Intaked 1st red ring, now scoring onto mogo
  chassis.drive_distance(-20);
  chassis.turn_to_angle(91);
  chassis.drive_distance(-20);
  chassis.turn_to_angle(45);
  chassis.drive_distance(-9);
  set_drive_velocity(10);
  chassis.drive_distance(-6);
  chain_stop();
  intake_stop();
  chain_ring_down();
  wait(0.4,seconds);
  chain_stop();
  ChainMotor.stop();
  hook_out();
  wait(0.2,seconds);
  //realeased stake into corner
  set_drive_velocity(80);
  chassis.drive_distance(15);
  chassis.turn_to_angle(0);
  intake_ring_in();
  chassis.drive_distance(25);//used to be 40
  chassis.turn_to_angle(18);
  chassis.drive_distance(48); //used to be 50
  chassis.turn_to_angle(230);
  chassis.drive_distance(-20);
  set_drive_velocity(30);
  hook_out();
  chassis.drive_distance(-10);
  hook_in();
  //Traveled to and grabbed mogo with no blue ring
  set_drive_velocity(80);
  wait(0.2,seconds);
  chassis.turn_to_angle(103);
  chassis.drive_distance(-40);
  chassis.turn_to_angle(115);
  wait(0.2,seconds);
  chassis.turn_to_angle(75);
  wait(0.2,seconds);
  chassis.turn_to_angle(95);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(135);
  set_drive_velocity(80);
  chassis.drive_distance(-6);
  hook_out();
  wait(0.3,seconds);
  chassis.drive_distance(15);
  //shoved mogo #2 into corner and backed out
  chassis.turn_to_angle(270);
  chassis.drive_distance(-40);
  chassis.turn_to_angle(240);
  chassis.drive_distance(-35);
  hook_in();
  chassis.turn_to_angle(270);
  chassis.drive_distance(-20);
  chassis.turn_to_angle(255);
  wait(0.2,seconds);
  chassis.turn_to_angle(285);
  wait(0.2,seconds);
  chassis.turn_to_angle(270);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(225);
  chassis.drive_distance(-5);
  hook_out();
  chain_ring_down();
  wait(0.4,seconds);
  chain_stop();
  chassis.drive_distance(25);


}

/**
 * Doesn't drive the robot, but just prints coordinates to the Brain screen 
 * so you can check if they are accurate to life. Push the robot around and
 * see if the coordinates increase like you'd expect.
 */

void three_point_auton_right(){ //slot 6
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