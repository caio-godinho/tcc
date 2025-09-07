#include "src/utils/color.hh"
#include <QDebug>
#include <qlist.h>
#include <src/worldstate/worldstate.h>

WorldState::WorldState() {
  _rawRobotsList[Color::BLUE] = QList<SSL_DetectionRobot>();
  _rawRobotsList[Color::YELLOW] = QList<SSL_DetectionRobot>();
  _trackedRobotsTeam[Color::BLUE] = Team();
  _trackedRobotsTeam[Color::YELLOW] = Team();
}

WorldState::~WorldState() {}

const QList<SSL_DetectionRobot>
WorldState::getRawRobotsList(Color color) const {
  return _rawRobotsList.constFind(color).value();
}

const Team WorldState::getTrackedRobotsTeam(Color color) const {
  return _trackedRobotsTeam.constFind(color).value();
}

void WorldState::setRawRobotsList(Color color,
                                  QList<SSL_DetectionRobot> rawList) {
  _rawRobotsList[color] = rawList;
}
void WorldState::setTrackedRobotsTeam(Color color, Team trackedTeam) {
  _trackedRobotsTeam[color] = trackedTeam;
}
