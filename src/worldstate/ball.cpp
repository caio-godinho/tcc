#include <src/worldstate/ball.h>

// Constructor: Initializes member variables to default values.
Ball::Ball() : _confidence(0.0f), _area(0), _x(0.0f), _y(0.0f), _z(0.0f) {}

// Destructor: Nothing special to do here for this class.
Ball::~Ball() {}

// --- Getter Implementations ---

float Ball::getConfidence() const { return _confidence; }

int Ball::getArea() const { return _area; }

float Ball::getX() const { return _x; }

float Ball::getY() const { return _y; }

float Ball::getZ() const { return _z; }

// --- Setter Implementations ---

void Ball::setConfidence(float conf) { _confidence = conf; }

void Ball::setArea(int a) { _area = a; }

void Ball::setX(float x_coord) { _x = x_coord; }

void Ball::setY(float y_coord) { _y = y_coord; }

void Ball::setZ(float z_coord) { _z = z_coord; }
