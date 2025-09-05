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

// --- Attribute Getters for a specific robot ---

float Team::getRobotConfidence(int robotId) const {
  const Robot *robot = getRobot(robotId);
  if (robot) {
    return robot->getConfidence();
  }
  qWarning() << "getRobotConfidence: Robot with ID" << robotId << "not found.";
  return 0.0f; // Return a default value
}

float Team::getRobotX(int robotId) const {
  const Robot *robot = getRobot(robotId);
  if (robot) {
    return robot->getX();
  }
  qWarning() << "getRobotX: Robot with ID" << robotId << "not found.";
  return 0.0f;
}

float Team::getRobotY(int robotId) const {
  const Robot *robot = getRobot(robotId);
  if (robot) {
    return robot->getY();
  }
  qWarning() << "getRobotY: Robot with ID" << robotId << "not found.";
  return 0.0f;
}

float Team::getRobotOrientation(int robotId) const {
  const Robot *robot = getRobot(robotId);
  if (robot) {
    return robot->getOrientation();
  }
  qWarning() << "getRobotOrientation: Robot with ID" << robotId << "not found.";
  return 0.0f;
}

float Team::getRobotHeight(int robotId) const {
  const Robot *robot = getRobot(robotId);
  if (robot) {
    return robot->getHeight();
  }
  qWarning() << "getRobotHeight: Robot with ID" << robotId << "not found.";
  return 0.0f;
}

// --- Attribute Setters for a specific robot ---

void Team::setRobotConfidence(int robotId, float confidence) {
  if (_team.contains(robotId)) {
    _team[robotId].setConfidence(confidence);
  } else {
    qWarning() << "setRobotConfidence: Robot with ID" << robotId
               << "not found.";
  }
}

void Team::setRobotX(int robotId, float x) {
  if (_team.contains(robotId)) {
    _team[robotId].setX(x);
  } else {
    qWarning() << "setRobotX: Robot with ID" << robotId << "not found.";
  }
}

void Team::setRobotY(int robotId, float y) {
  if (_team.contains(robotId)) {
    _team[robotId].setY(y);
  } else {
    qWarning() << "setRobotY: Robot with ID" << robotId << "not found.";
  }
}

void Team::setRobotOrientation(int robotId, float orientation) {
  if (_team.contains(robotId)) {
    _team[robotId].setOrientation(orientation);
  } else {
    qWarning() << "setRobotOrientation: Robot with ID" << robotId
               << "not found.";
  }
}

void Team::setRobotHeight(int robotId, float height) {
  if (_team.contains(robotId)) {
    _team[robotId].setHeight(height);
  } else {
    qWarning() << "setRobotHeight: Robot with ID" << robotId << "not found.";
  }
}
