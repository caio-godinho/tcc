#include "gameobject.h"
#include <GEARSystem/Types/position.hh>

GameObject::GameObject()
    : _confidence(0.0f), _position(false, 0.0f, 0.0f, 0.0f),
      _velocity(false, 0.0f, 0.0f) {}

GameObject::GameObject(float conf, Position pos, Velocity vel)
    : _confidence(conf), _position(pos), _velocity(vel) {}

GameObject::~GameObject() {}

// --- Getter Implementations ---

float GameObject::getConfidence() const { return _confidence; }

Position GameObject::getPosition() const { return _position; }

Velocity GameObject::getVelocity() const { return _velocity; }

// --- Setter Implementations ---

void GameObject::setConfidence(float conf) { _confidence = conf; }

void GameObject::setPosition(Position pos) { _position = pos; }

void GameObject::setPositionUnknown() { _position.setUnknown(); }

void GameObject::setPositionKnown() {
  Position aux = _position;
  _position = Position(true, aux.x(), aux.y(), aux.z());
}

void GameObject::setVelocity(Velocity vel) { _velocity = vel; }
