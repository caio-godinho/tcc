#include "gameobject.h"

GameObject::GameObject() : _confidence(0.0f) {}

GameObject::~GameObject() {}

// --- Getter Implementations ---

float GameObject::getConfidence() const { return _confidence; }

Position GameObject::getPosition() const { return _position; }

Velocity GameObject::getVelocity() const { return _velocity; }

// --- Setter Implementations ---

void GameObject::setConfidence(float conf) { _confidence = conf; }

void GameObject::setPosition(Position pos) { _position = pos; }

void GameObject::setVelocity(Velocity vel) { _velocity = vel; }
