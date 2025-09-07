#include "src/worldstate/eyeteam.h"
#include <QDebug>
#include <qlist.h>
#include <src/worldstate/worldstate.h>

WorldState::WorldState() {
  EyeTeam::Color blue = EyeTeam::Color::BLUE;
  EyeTeam::Color yellow = EyeTeam::Color::YELLOW;
  _rawRobotsTeam.insert(blue, EyeTeam(blue, QString("rawRobotsTeamBlue")));
  _rawRobotsTeam.insert(yellow, EyeTeam(blue, QString("rawRobotsTeamYellow")));
  _trackedRobotsTeam.insert(blue,
                            EyeTeam(blue, QString("trackedRobotsTeamBlue")));
  _trackedRobotsTeam.insert(yellow,
                            EyeTeam(blue, QString("trackedRobotsTeamYellow")));
}

WorldState::~WorldState() {}

EyeTeam *WorldState::getRawRobotsTeam(EyeTeam::Color color) {
  // _rawRobotsTeam[color] returns a temporary object. The line bellow returns
  // the address of the team object stored internally
  return &(_rawRobotsTeam.find(color).value());
}

EyeTeam *WorldState::getTrackedRobotsTeam(EyeTeam::Color color) {
  return &(_trackedRobotsTeam.find(color).value());
}

void WorldState::setRawRobotsTeam(EyeTeam::Color color, EyeTeam rawTeam) {
  _rawRobotsTeam.insert(color, rawTeam);
}
void WorldState::setTrackedRobotsTeam(EyeTeam::Color color,
                                      EyeTeam trackedTeam) {
  _trackedRobotsTeam.insert(color, trackedTeam);
}
