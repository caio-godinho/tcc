#include "src/worldstate/robot.h"

Robot::Robot() : GameObject(), _robotId(0), _height(0.0f), _inGame(false) {}

Robot::~Robot() {}

// --- Getter Implementations ---

int Robot::getRobotId() const { return _robotId; }

Angle Robot::getOrientation() const { return _orientation; }

AngularSpeed Robot::getAngularSpeed() const { return _angularSpeed; }

float Robot::getHeight() const { return _height; }

bool Robot::isInGame() const { return _inGame; }

// --- Setter Implementations ---

void Robot::setRobotId(int id) { _robotId = id; }

void Robot::setOrientation(Angle orient) { _orientation = orient; }

void Robot::setAngularSpeed(AngularSpeed angSpeed) { _angularSpeed = angSpeed; }

void Robot::setHeight(float h) { _height = h; }

void Robot::setInGame(bool inGame) { _inGame = inGame; }
