#include <src/worldstate/robot.h>

Robot::Robot() {}

Robot::~Robot() {}

// --- Getter Implementations ---

float Robot::getConfidence() const { return _confidence; }

int Robot::getRobotId() const { return _robot_id; }

Position Robot::getPosition() const { return _position; }

Velocity Robot::getVelocity() const { return _velocity; }

Angle Robot::getOrientation() const { return _orientation; }

AngularSpeed Robot::getAngularSpeed() const { return _angularSpeed; }

float Robot::getHeight() const { return _height; }

// --- Setter Implementations ---

void Robot::setConfidence(float conf) { _confidence = conf; }

void Robot::setRobotId(int id) { _robot_id = id; }

void Robot::setPosition(Position pos) { _position = pos; }

void Robot::setOrientation(Angle orient) { _orientation = orient; }

void Robot::setVelocity(Velocity vel) { _velocity = vel; }

void Robot::setAngularSpeed(AngularSpeed angSpeed) { _angularSpeed = angSpeed; }

void Robot::setHeight(float h) { _height = h; }
