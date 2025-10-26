#include "src/worldstate/eyeteam.h"
#include <QDebug>
#include <qlist.h>
#include <src/worldstate/worldstate.h>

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

QMap<EyeTeam::Color, EyeTeam> *WorldState::getRawRobotsTeamsMutable() {
  return &_rawRobotsTeam;
}

EyeTeam *WorldState::getRawRobotsTeamMutable(EyeTeam::Color color) {
  // .find() returns an iterator, .value() gets the object
  return &(_rawRobotsTeam.find(color).value());
}

QMap<EyeTeam::Color, EyeTeam> *WorldState::getTrackedRobotsTeamsMutable() {
  return &_trackedRobotsTeam;
}

EyeTeam *WorldState::getTrackedRobotsTeamMutable(EyeTeam::Color color) {
  // .find() returns an iterator, .value() gets the object
  return &(_rawRobotsTeam.find(color).value());
}

QList<Ball> *WorldState::getRawBallsMutable() { return &_rawBalls; }

QList<Ball> *WorldState::getTrackedBallsMutable() { return &_trackedBalls; }
// --- Const Getters ---

EyeTeam *WorldState::getRawRobotsTeam(EyeTeam::Color color) {
  // Use .constFind() because this is a const method
  auto it = _rawRobotsTeam.find(color);
  if (it != _rawRobotsTeam.end()) {
    return &it.value();
  }
  return nullptr;
}

EyeTeam *WorldState::getTrackedRobotsTeam(EyeTeam::Color color) {
  // Use .constFind() because this is a const method
  auto it = _trackedRobotsTeam.find(color);
  if (it != _trackedRobotsTeam.end()) {
    return &it.value();
  }
  return nullptr;
}

const QList<Ball> &WorldState::getRawBalls() const { return _rawBalls; }

const QList<Ball> &WorldState::getTrackedBalls() const { return _trackedBalls; }

void WorldState::setRawRobotsTeam(EyeTeam::Color color, EyeTeam &rawTeam) {
  _rawRobotsTeam[color] = rawTeam;
}

void WorldState::setTrackedRobotsTeam(EyeTeam::Color color,
                                      EyeTeam &trackedTeam) {
  _trackedRobotsTeam[color] = trackedTeam;
}

void WorldState::setRawBalls(QList<Ball> balls) { _rawBalls = balls; }

void WorldState::setTrackedBalls(QList<Ball> balls) { _trackedBalls = balls; }
