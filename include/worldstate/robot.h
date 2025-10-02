#ifndef ROBOT_H
#define ROBOT_H

#include "include/worldstate/gameobject.h"
#include <GEARSystem/Types/angle.hh>
#include <GEARSystem/Types/angularspeed.hh>

class Robot : public GameObject {
public:
  Robot();
  ~Robot();

  // --- Getter Methods ---

  /**
   * @brief Gets the ID of the robot.
   * @return The unique integer ID of the robot.
   */
  int getRobotId() const;

  /**
   * @brief Gets the orientation of the robot.
   * @return The orientation in [rad].
   */
  Angle getOrientation() const;

  /**
   * @brief Gets the angular speed of the robot.
   * @return The angular speed with value in [rad/s].
   */
  AngularSpeed getAngularSpeed() const;

  /**
   * @brief Gets the configured height of the robot.
   * @return The height in [m].
   */
  float getHeight() const;

  /**
   * @brief Gets the in-game status of the robot.
   * @return True if the robot is considered in-game, false otherwise.
   */
  bool isInGame() const;

  // --- Setter Methods ---

  /**
   * @brief Sets the ID of the robot.
   * @param id The unique integer ID for the robot.
   */
  void setRobotId(int id);

  /**
   * @brief Sets the orientation of the robot.
   * @param orient The orientation in [rad].
   */
  void setOrientation(Angle orient);

  /**
   * @brief Sets the angular speed of the robot.
   * @param angSpeed The angular speed of the robot with value in [rad/s].
   */
  void setAngularSpeed(AngularSpeed angSpeed);

  /**
   * @brief Sets the configured height of the robot.
   * @param h The height in [m].
   */
  void setHeight(float h);

  /**
   * @brief Sets the in-game status of the robot.
   * @param inGame The new in-game status.
   */
  void setInGame(bool inGame);

private:
  int _robotId;
  float _height;
  Angle _orientation;
  AngularSpeed _angularSpeed;
  bool _inGame;
};

#endif // ROBOT_H
