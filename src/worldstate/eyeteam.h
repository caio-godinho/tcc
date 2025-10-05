#ifndef EYETEAM_H
#define EYETEAM_H

#include <QHash>
#include <src/worldstate/robot.h>

#define FIRST_TEAM 0
#define LAST_TEAM 1
#define MAX_NUM_IDS 16

class EyeTeam {
public:
  // A team's possible colors
  enum class Color { YELLOW = 0, BLUE = 1 };

  EyeTeam(Color teamColor);
  EyeTeam();
  ~EyeTeam();

  /**
   * @brief Sets the color of the team.
   * @param newColor The new color for the team.
   */
  // void setColor(Color newColor);

  /**
   * @brief Gets the color of the team.
   * @return The current color of the team.
   */
  // Color getColor() const;

  /**
   * @brief Adds a new robot to the team.
   * @details Fails if a robot with the same ID already exists.
   * @param robot The Robot object to add.
   * @return True if the robot was added successfully, false otherwise.
   */
  bool addRobot(const Robot &robot);

  /**
   * @brief Retrieves the entire team of robots.
   * @return A const reference to the hash map of robots.
   */
  const QHash<int, Robot> &getRobots() const;

  /**
   * @brief Retrieves a specific robot from the team by its ID.
   * @param robotId The ID of the robot to retrieve.
   * @return A const pointer to the Robot object if found, otherwise nullptr.
   */
  const Robot *getRobot(int robotId) const;

  // --- Getter Methods for Robot Attributes ---

  /**
   * @brief Gets the confidence of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's confidence value, or 0.0 if not found.
   */
  float getRobotConfidence(int robotId) const;

  /**
   * @brief Gets the position of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's position, or a default Position if not found.
   */
  Position getRobotPosition(int robotId) const;

  /**
   * @brief Gets the velocity of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's velocity, or a default Velocity if not found.
   */
  Velocity getRobotVelocity(int robotId) const;

  /**
   * @brief Gets the orientation of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's orientation, or a default Angle if not found.
   */
  Angle getRobotOrientation(int robotId) const;

  /**
   * @brief Gets the angular speed of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's angular speed, or a default AngularSpeed if not found.
   */
  AngularSpeed getRobotAngularSpeed(int robotId) const;

  /**
   * @brief Gets the height of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's height, or 0.0 if not found.
   */
  float getRobotHeight(int robotId) const;

  /**
   * @brief Gets the in-game status of a specific robot.
   * @param robotId The ID of the robot.
   * @return The robot's in-game status, or false if not found.
   */
  bool isRobotInGame(int robotId) const;

  // --- Setter Methods for Robot Attributes ---

  /**
   * @brief Sets the confidence of a specific robot.
   * @param robotId The ID of the robot.
   * @param conf The new confidence value.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotConfidence(int robotId, float conf);

  /**
   * @brief Sets the position of a specific robot.
   * @param robotId The ID of the robot to update.
   * @param pos The new position for the robot.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotPosition(int robotId, const Position &pos);

  /**
   * @brief Sets the velocity of a specific robot.
   * @param robotId The ID of the robot to update.
   * @param vel The new velocity for the robot.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotVelocity(int robotId, const Velocity &vel);

  /**
   * @brief Sets the orientation of a specific robot.
   * @param robotId The ID of the robot to update.
   * @param orient The new orientation for the robot.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotOrientation(int robotId, const Angle &orient);

  /**
   * @brief Sets the angular speed of a specific robot.
   * @param robotId The ID of the robot to update.
   * @param angSpeed The new angular speed for the robot.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotAngularSpeed(int robotId, const AngularSpeed &angSpeed);

  /**
   * @brief Sets the height of a specific robot.
   * @param robotId The ID of the robot to update.
   * @param h The new height for the robot.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotHeight(int robotId, float h);

  /**
   * @brief Sets the in-game status of a specific robot.
   * @param robotId The ID of the robot to update.
   * @param inGame The new in-game status for the robot.
   * @return True on success, false if the robot ID is not found.
   */
  bool setRobotInGameStatus(int robotId, bool inGame);

private:
  // The data structure for a single team.
  QHash<int, Robot> _team;

  // The color of the team
  // Color _color;
};

#endif // EYETEAM_H
