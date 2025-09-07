#ifndef BALL_H
#define BALL_H

#include <GEARSystem/Types/position.hh>
#include <GEARSystem/Types/velocity.hh>

class Ball {
public:
  // Constructor
  Ball();
  // Destructor
  ~Ball();

  // --- Getter Methods ---

  // Gets the confidence of the detection.
  // @return The confidence value in the range [0, 1].
  float getConfidence() const;

  // Gets the area of the ball detection in pixels.
  // @return The area in pixels.
  int getArea() const;

  // Gets the position of the robot.
  // @return The position with coordiantes in [m].
  Position getPosition() const;

  // Gets the 2D velocity of the robot.
  // @return The velocity with value in [m/s].
  Velocity getVelocity() const;

  // --- Setter Methods ---

  // Sets the confidence of the detection.
  // @param conf The confidence value, typically in [0, 1].
  void setConfidence(float conf);

  // Sets the area of the ball detection.
  // @param a The area in pixels.
  void setArea(int a);

  // Sets the X and Y-coordinate of the robot.
  // @param pos The position of the robot with coordiantes in [m].
  void setPosition(Position pos);

  // Sets the 2D velocity of the robot.
  // @param pos The velocity of the robot with coordiantes in [m/s].
  void setVelocity(Velocity vel);

private:
  // Confidence in [0-1] of the detection
  float _confidence;

  int _area;

  // X, Y and Z coordinates in [m]
  Position _position;

  // 2D velocity in [m/s]
  Velocity _velocity;
};

#endif // BALL_H
