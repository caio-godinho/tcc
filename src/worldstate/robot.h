#ifndef ROBOT_H
#define ROBOT_H

class Robot {
public:
  // Constructor
  Robot();
  // Destructor
  ~Robot();

  // --- Getter Methods ---

  // Gets the confidence of the detection.
  // @return The confidence value in the range [0, 1].
  float getConfidence() const;

  // Gets the ID of the robot.
  // @return The unique integer ID of the robot.
  int getRobotId() const;

  // Gets the X-coordinate of the robot.
  // @return The X-coordinate in millimeters.
  float getX() const;

  // Gets the Y-coordinate of the robot.
  // @return The Y-coordinate in millimeters.
  float getY() const;

  // Gets the orientation of the robot.
  // @return The orientation in radians.
  float getOrientation() const;

  // Gets the configured height of the robot.
  // @return The height in millimeters.
  float getHeight() const;

  // --- Setter Methods ---

  // Sets the confidence of the detection.
  // @param conf The confidence value, typically in [0, 1].
  void setConfidence(float conf);

  // Sets the ID of the robot.
  // @param id The unique integer ID for the robot.
  void setRobotId(int id);

  // Sets the X-coordinate of the robot.
  // @param x_coord The X-coordinate in millimeters.
  void setX(float x_coord);

  // Sets the Y-coordinate of the robot.
  // @param y_coord The Y-coordinate in millimeters.
  void setY(float y_coord);

  // Sets the orientation of the robot.
  // @param orient The orientation in radians.
  void setOrientation(float orient);

  // Sets the configured height of the robot.
  // @param h The height in millimeters.
  void setHeight(float h);

private:
  // Confidence in [0-1] of the detection
  float _confidence;
  // Id of the robot
  int _robot_id;
  // X-coordinate in [mm]
  float _x;
  // Y-coordinate in [mm]
  float _y;
  // Orientation in [rad]
  float _orientation;
  // Height, as configured in ssl-vision for the respective team
  float _height;
};

#endif // ROBOT_H
