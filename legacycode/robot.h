#ifndef ROBOT_H
#define ROBOT_H

#include <GEARSystem/Types/angle.hh>
#include <GEARSystem/Types/angularspeed.hh>
#include <GEARSystem/Types/position.hh>
#include <GEARSystem/Types/velocity.hh>

class Robot {
public:
  Robot();
  ~Robot();

  // --- Getter Methods ---

  // Gets the confidence of the detection.
  // @return The confidence value in the range [0, 1].
  float getConfidence() const;

  // Gets the ID of the robot.
  // @return The unique integer ID of the robot.
  int getRobotId() const;

  // Gets the position of the robot.
  // @return The position with coordiantes in [m].
  Position getPosition() const;

  // Gets the 2D velocity of the robot.
  // @return The velocity with value in [m/s].
  Velocity getVelocity() const;

  // Gets the orientation of the robot.
  // @return The orientation in [rad].
  Angle getOrientation() const;

  // Gets the angular speed of the robot.
  // @return The angular speed with value in [rad/s].
  AngularSpeed getAngularSpeed() const;

  // Gets the configured height of the robot.
  // @return The height in [m].
  float getHeight() const;

  // --- Setter Methods ---

  // Sets the confidence of the detection.
  // @param conf The confidence value, typically in [0, 1].
  void setConfidence(float conf);

  // Sets the ID of the robot.
  // @param id The unique integer ID for the robot.
  void setRobotId(int id);

  // Sets the X and Y-coordinate of the robot.
  // @param pos The position of the robot with coordiantes in [m].
  void setPosition(Position pos);

  // Sets the 2D velocity of the robot.
  // @param pos The velocity of the robot with coordiantes in [m/s].
  void setVelocity(Velocity vel);

  // Sets the angular speed of the robot.
  // @param pos The angular speed of the robot with coordiantes in [rad/s].
  void setAngularSpeed(AngularSpeed angSpeed);

  // Sets the orientation of the robot.
  // @param orient The orientation in [rad].
  void setOrientation(Angle orient);

  // Sets the configured height of the robot.
  // @param h The height in [m].
  void setHeight(float h);

private:
  // Confidence in [0-1] of the detection
  float _confidence;

  // Id of the robot
  int _robot_id;

  // Height, as configured in ssl-vision for the respective team in [m]
  float _height;

  // X and Y-coordinate in [m]
  Position _position;

  // Orientation in [rad]
  Angle _orientation;

  // 2D velocity in [m/s]
  Velocity _velocity;

  // Angular speed in [rad/s]
  AngularSpeed _angularSpeed;
};

#endif // ROBOT_H
