#include "src/worldstate/ball.h"

Ball::Ball() : _area(0) {}

Ball::~Ball() {}

// --- Getter Implementations ---

int Ball::getArea() const { return _area; }

// --- Setter Implementations ---

void Ball::setArea(int a) { _area = a; }
