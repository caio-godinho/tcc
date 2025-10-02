#include "include/worldstate/eyeteam.h"
#include <QDebug>
#include <QLoggingCategory>

// Define a logging category for this class.
Q_LOGGING_CATEGORY(EYETEAM, "worldstate.eyeteam")

// EyeTeam::EyeTeam(Color teamColor) : _color(teamColor) {}
EyeTeam::EyeTeam(Color teamColor) {}

EyeTeam::EyeTeam() {};

EyeTeam::~EyeTeam() {}

bool EyeTeam::addRobot(const Robot &robot) {
  int id = robot.getRobotId();
  if (_team.contains(id)) {
    qCWarning(EYETEAM) << "Cannot add robot: ID" << id
                       << "already exists in the team.";
    return false;
  }
  _team.insert(id, robot);
  return true;
}

const Robot *EyeTeam::getRobot(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it != _team.constEnd()) {
    return &it.value();
  }
  return nullptr;
}

const QHash<int, Robot> &EyeTeam::getRobots() const { return _team; }

// --- Getter Method Implementations ---

float EyeTeam::getRobotConfidence(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get confidence: Robot ID" << robotId
                       << "not found.";
    return 0.0f;
  }
  return it.value().getConfidence();
}

Position EyeTeam::getRobotPosition(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get position: Robot ID" << robotId
                       << "not found.";
    return Position();
  }
  return it.value().getPosition();
}

Velocity EyeTeam::getRobotVelocity(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get velocity: Robot ID" << robotId
                       << "not found.";
    return Velocity();
  }
  return it.value().getVelocity();
}

Angle EyeTeam::getRobotOrientation(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get orientation: Robot ID" << robotId
                       << "not found.";
    return Angle();
  }
  return it.value().getOrientation();
}

AngularSpeed EyeTeam::getRobotAngularSpeed(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get angular speed: Robot ID" << robotId
                       << "not found.";
    return AngularSpeed();
  }
  return it.value().getAngularSpeed();
}

float EyeTeam::getRobotHeight(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get height: Robot ID" << robotId
                       << "not found.";
    return 0.0f;
  }
  return it.value().getHeight();
}

bool EyeTeam::isRobotInGame(int robotId) const {
  auto it = _team.constFind(robotId);
  if (it == _team.constEnd()) {
    qCWarning(EYETEAM) << "Cannot get in-game status: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  return it.value().isInGame();
}

// EyeTeam::Color EyeTeam::getColor() const { return _color; }

// --- Setter Method Implementations ---

bool EyeTeam::setRobotConfidence(int robotId, float conf) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set confidence: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setConfidence(conf);
  return true;
}

bool EyeTeam::setRobotPosition(int robotId, const Position &pos) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set position: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setPosition(pos);
  return true;
}

bool EyeTeam::setRobotVelocity(int robotId, const Velocity &vel) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set velocity: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setVelocity(vel);
  return true;
}

bool EyeTeam::setRobotOrientation(int robotId, const Angle &orient) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set orientation: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setOrientation(orient);
  return true;
}

bool EyeTeam::setRobotAngularSpeed(int robotId, const AngularSpeed &angSpeed) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set angular speed: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setAngularSpeed(angSpeed);
  return true;
}

bool EyeTeam::setRobotHeight(int robotId, float h) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set height: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setHeight(h);
  return true;
}

bool EyeTeam::setRobotInGameStatus(int robotId, bool inGame) {
  auto it = _team.find(robotId);
  if (it == _team.end()) {
    qCWarning(EYETEAM) << "Cannot set in-game status: Robot ID" << robotId
                       << "not found.";
    return false;
  }
  it.value().setInGame(inGame);
  return true;
}

// void EyeTeam::setColor(Color newColor) { _color = newColor; }
