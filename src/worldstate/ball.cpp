#include <src/worldstate/ball.h>

Ball::Ball() {}

Ball::~Ball() {}

// --- Getter Implementations ---

float Ball::getConfidence() const { return _confidence; }

int Ball::getArea() const { return _area; }

Position Ball::getPosition() const { return _position; }

Velocity Ball::getVelocity() const { return _velocity; }

// --- Setter Implementations ---

void Ball::setConfidence(float conf) { _confidence = conf; }

void Ball::setArea(int a) { _area = a; }

void Ball::setPosition(Position pos) { _position = pos; }

void Ball::setVelocity(Velocity vel) { _velocity = vel; }
