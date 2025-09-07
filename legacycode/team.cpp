#include <QDebug>
#include <src/worldstate/team.h>

Team::Team() {}

Team::~Team() {}

bool Team::addRobot(const Robot &robot) {
  int id = robot.getRobotId();
  if (_team.contains(id)) {
    qWarning() << "Cannot add robot: ID" << id << "already exists in the team.";
    return false;
  }
  _team.insert(id, robot);
  return true;
}

bool Team::updateRobot(const Robot &robot) {
  int id = robot.getRobotId();
  if (!_team.contains(id)) {
    qWarning() << "Cannot update robot: ID" << id << "not found in the team.";
    return false;
  }
  _team[id] = robot;
  return true;
}

const Robot *Team::getRobot(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it != _team.constEnd()) {
    // it.value() returns a const reference to the actual object in the hash,
    return &it.value();
  }
  return nullptr;
}

const QHash<int, Robot> &Team::getRobots() const { return _team; }
