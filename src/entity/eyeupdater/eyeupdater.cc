/***
 * Warthog Robotics
 * University of Sao Paulo (USP) at Sao Carlos
 * http://www.warthog.sc.usp.br/
 *
 * This file is part of WREye project.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 ***/

#include "eyeupdater.hh"
#include <iostream>
#include <src/entity/eyeclient/eyeclient.h>
#include <src/object/wrobjects.h>

QString EyeUpdater::name() { return "EyeUpdater"; }

EyeUpdater::EyeUpdater(FieldAreas::FieldArea fieldLimit, bool enableLossFilter,
                       bool enableKalmanFilter, bool enableNoiseFilter,
                       bool debugDetection, bool debugGeometry,
                       bool writeLogs) {
  _fieldLimit = fieldLimit;
  _debugDetection = debugDetection;
  _debugGeometry = debugGeometry;

  // Create Sensor (GEARSystem)
  _sensor = new Sensor();

  // Initialize robot objects
  QHash<int, Robot *> yellowRobots;
  QHash<int, Robot *> blueRobots;
  int kalmantype_robots =
      enableKalmanFilter ? KALMANTYPE_EXTENDED : KALMANTYPE_NO_KALMAN;
  for (int id = 0; id < MAX_ROBOTS; id++) {
    Robot *yellowRobot = new Robot(
        Colors::YELLOW, _yellowTeamIndex, id, enableLossFilter,
        kalmantype_robots, enableNoiseFilter, debugDetection, writeLogs);
    yellowRobot->setSensor(_sensor);
    yellowRobots.insert(id, yellowRobot);

    Robot *blueRobot = new Robot(Colors::BLUE, _blueTeamIndex, id,
                                 enableLossFilter, kalmantype_robots,
                                 enableNoiseFilter, debugDetection, writeLogs);
    blueRobot->setSensor(_sensor);
    blueRobots.insert(id, blueRobot);
  }
  _objRobots.insert(Colors::YELLOW, yellowRobots);
  _objRobots.insert(Colors::BLUE, blueRobots);

  // Initialize ball object
  int kalmantype_ball =
      enableKalmanFilter ? KALMANTYPE_VANILLA : KALMANTYPE_NO_KALMAN;
  _objBall = new Ball(enableLossFilter, kalmantype_ball, enableNoiseFilter,
                      debugDetection, writeLogs);
  _objBall->setSensor(_sensor);

  // Initialize robot multi object filters
  QHash<int, MultiObjectFilter *> yellowRobotsFilter;
  QHash<int, MultiObjectFilter *> blueRobotsFilter;
  for (int id = 0; id < MAX_ROBOTS; id++) {
    MultiObjectFilter *yellowRobotFilter = new MultiObjectFilter();
    yellowRobotsFilter.insert(id, yellowRobotFilter);

    MultiObjectFilter *blueRobotFilter = new MultiObjectFilter();
    blueRobotsFilter.insert(id, blueRobotFilter);
  }
  _multiFilterRobots.insert(Colors::YELLOW, yellowRobotsFilter);
  _multiFilterRobots.insert(Colors::BLUE, blueRobotsFilter);

  // Initialize ball multi object filtering
  _multiFilterBall = new MultiObjectFilter();

  // Frequency
  this->setLoopFrequency(60); // Hz

  _writeLogs = writeLogs;
  if (writeLogs) {
    std::cout << "logs are enabled" << std::endl;
  } else {
    std::cout << "logs are disabled" << std::endl;
  }
}

EyeUpdater::~EyeUpdater() {
  // Sensor
  delete _sensor;

  // Robot objects
  QList<QHash<int, Robot *>> robots = _objRobots.values();
  for (int i = 0; i < robots.size(); i++) {
    QList<Robot *> colorRobots = robots.at(i).values();

    for (int id = 0; id < colorRobots.size(); id++)
      delete colorRobots.at(id);
  }

  // Ball object
  delete _objBall;

  // Robots multi object filtering
  QList<QHash<int, MultiObjectFilter *>> robotsFilter =
      _multiFilterRobots.values();
  for (int i = 0; i < robotsFilter.size(); i++) {
    QList<MultiObjectFilter *> colorRobots = robotsFilter.at(i).values();

    for (int id = 0; id < colorRobots.size(); id++)
      delete colorRobots.at(id);
  }

  // Ball multi object filtering
  delete _multiFilterBall;
}

QList<Robot *> EyeUpdater::getRobotObjects() const {
  // Generate robots list
  QList<Robot *> yellowRobots = _objRobots.value(Colors::YELLOW).values();
  QList<Robot *> blueRobots = _objRobots.value(Colors::BLUE).values();

  return QList<Robot *>(yellowRobots + blueRobots);
}

Ball *EyeUpdater::getBallObject() const { return _objBall; }

bool EyeUpdater::hasDetectionUpdates(int timeout) const {
  return _newDetectionUpdates.tryAcquire(1, timeout);
}

bool EyeUpdater::hasGeometryUpdates() const {
  return _newGeometryUpdates.tryAcquire();
}

void EyeUpdater::initialization() {

  // WRBackbone connect (as Sensor)
  _sensor->connect("127.0.0.1", 0);
  if (_sensor->isConnected())
    cout << ">> WREye: Connected to WRBackbone.\n";
  else {
    cout << ">> WREye: [ERROR] Cannot connect to WRBackbone.\n";
    this->stopRunning();
    return;
  }

  // Sensor configuration
  _sensor->addBall(0);
  _sensor->addTeam(0, "Warthog Robotics");
  _sensor->addTeam(1, "Opponent");
  std::cout << ">> WREye: Teams #0 (yellow) and #1 (blue) created.\n";
  for (int i = 0; i < 12; i++) {
    _sensor->addPlayer(0, i);
    _sensor->addPlayer(1, i);
    std::cout << ">> WREye: Player #" << i << " created.\n";
  }

  // Debug config
  cout.setf(ios::fixed, ios::floatfield);
  cout.precision(2);
}

void EyeUpdater::finalization() { _sensor->disconnect(); }
