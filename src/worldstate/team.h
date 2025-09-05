#ifndef TEAM_H
#define TEAM_H

#include <QHash>
#include <src/worldstate/robot.h>

class Team {
public:
  Team();
  ~Team();

  // Adds a new robot to the team. Fails if a robot with the same ID already
  // exists.
  // @param robot The Robot object to add.
  // @return True if the robot was added successfully, false otherwise.
  bool addRobot(const Robot &robot);

  // Updates an existing robot on the team. Fails if no robot with that ID
  // exists.
  // @param robot The Robot object with updated data.
  // @return True if the robot was updated successfully, false otherwise.
  bool updateRobot(const Robot &robot);

  // Retrieves the entire team of robots.
  // @return A const reference to the hash map of robots.
  const QHash<int, Robot> &getRobots() const;

  // --- Attribute Getters for a specific robot ---
  float getRobotConfidence(int robotId) const;
  float getRobotX(int robotId) const;
  float getRobotY(int robotId) const;
  float getRobotOrientation(int robotId) const;
  float getRobotHeight(int robotId) const;

  // --- Attribute Setters for a specific robot ---
  void setRobotConfidence(int robotId, float confidence);
  void setRobotX(int robotId, float x);
  void setRobotY(int robotId, float y);
  void setRobotOrientation(int robotId, float orientation);
  void setRobotHeight(int robotId, float height);

private:
  // The data structure for a single team.
  // A hash map of robots, keyed by their ID.
  QHash<int, Robot> _team;

  // Retrieves a specific robot from the team by its ID.
  // @param robotId The ID of the robot to retrieve.
  // @return A const pointer to the Robot object if found, otherwise nullptr.
  const Robot *getRobot(int robotId) const;
};

#endif // TEAM_H
