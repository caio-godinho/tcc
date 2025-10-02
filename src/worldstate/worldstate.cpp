#include "include/worldstate/worldstate.h"
#include "include/worldstate/eyeteam.h"
#include <QDebug>
#include <qlist.h>

WorldState::WorldState() : _rawRobotsTeam(), _trackedRobotsTeam() {
  _rawRobotsTeam.insert(EyeTeam::Color::BLUE, EyeTeam(EyeTeam::Color::BLUE));
  _rawRobotsTeam.insert(EyeTeam::Color::YELLOW,
                        EyeTeam(EyeTeam::Color::YELLOW));
  _trackedRobotsTeam.insert(EyeTeam::Color::BLUE,
                            EyeTeam(EyeTeam::Color::BLUE));
  _trackedRobotsTeam.insert(EyeTeam::Color::YELLOW,
                            EyeTeam(EyeTeam::Color::YELLOW));
}

WorldState::~WorldState() {}

// --- Mutable Getters ---

EyeTeam *WorldState::getRawRobotsTeamMutable(EyeTeam::Color color) {
  // .find() returns an iterator, .value() gets the object
  return &(_rawRobotsTeam.find(color).value());
}

EyeTeam *WorldState::getTrackedRobotsTeamMutable(EyeTeam::Color color) {
  // .find() returns an iterator, .value() gets the object
  return &(_rawRobotsTeam.find(color).value());
}

QList<Ball> *WorldState::getRawBallsMutable() { return &_rawBalls; }

QList<Ball> *WorldState::getTrackedBallsMutable() { return &_trackedBalls; }
// --- Const Getters ---

const EyeTeam *WorldState::getRawRobotsTeam(EyeTeam::Color color) const {
  // Use .constFind() because this is a const method
  auto it = _rawRobotsTeam.constFind(color);
  if (it != _rawRobotsTeam.constEnd()) {
    return &it.value();
  }
  return nullptr;
}

const EyeTeam *WorldState::getTrackedRobotsTeam(EyeTeam::Color color) const {
  // Use .constFind() because this is a const method
  auto it = _trackedRobotsTeam.constFind(color);
  if (it != _trackedRobotsTeam.constEnd()) {
    return &it.value();
  }
  return nullptr;
}

const QList<Ball> &WorldState::getRawBalls() const { return _rawBalls; }
const QList<Ball> &WorldState::getTrackedBalls() const { return _trackedBalls; }
