#include "src/worldstate/ball.h"
#include "src/worldstate/gameobject.h"
#include <GEARSystem/Types/velocity.hh>

Ball::Ball() : GameObject(), _area(0) {}

Ball::Ball(float conf, Position pos, Velocity vel, int area)
    : GameObject(conf, pos, vel), _area(area) {}
Ball::~Ball() {}

// --- Getter Implementations ---

int Ball::getArea() const { return _area; }

// --- Setter Implementations ---

void Ball::setArea(int a) { _area = a; }
