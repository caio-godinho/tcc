#include <src/worldstate/robot.h>

// Constructor: Initializes member variables to default values.
Robot::Robot()
    : _confidence(0.0f), _robot_id(-1), _x(0.0f), _y(0.0f), _orientation(0.0f),
      _height(0.0f) {}

// Destructor: Nothing special to do here for this class.
Robot::~Robot() {}

// --- Getter Implementations ---

float Robot::getConfidence() const { return _confidence; }

int Robot::getRobotId() const { return _robot_id; }

float Robot::getX() const { return _x; }

float Robot::getY() const { return _y; }

float Robot::getOrientation() const { return _orientation; }

float Robot::getHeight() const { return _height; }

// --- Setter Implementations ---

void Robot::setConfidence(float conf) { _confidence = conf; }

void Robot::setRobotId(int id) { _robot_id = id; }

void Robot::setX(float x_coord) { _x = x_coord; }

void Robot::setY(float y_coord) { _y = y_coord; }

void Robot::setOrientation(float orient) { _orientation = orient; }

void Robot::setHeight(float h) { _height = h; }
