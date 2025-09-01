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

#ifndef EYEUPDATER_H
#define EYEUPDATER_H

#include <GEARSystem/gearsystem.hh>
#include <QReadWriteLock>

#include "multiobject/multiobjectfilter.hh"
#include "robottracker.hh"
#include <3rdparty/vision_client/robocup_ssl_client.h>
#include <src/entity/entity.hh>
#include <src/entity/eyebase.hh>
#include <src/utils/color.hh>
#include <src/utils/fieldarea.hh>

#define MAX_ROBOTS 16
#define MM2METER (1 / 1000.0)

class EyeUpdater : public Entity {
public:
  EyeUpdater(FieldAreas::FieldArea fieldLimit = FieldAreas::ALL,
             bool enableLossFilter = true, bool enableKalmanFilter = true,
             bool enableNoiseFilter = true, bool debugDetection = false,
             bool debugGeometry = false, bool writeLogs = true);
  ~EyeUpdater();

  virtual SSL_GeometryFieldSize getFieldGeometry() const = 0;

  QList<Robot *> getRobotObjects() const;
  Ball *getBallObject() const;
  bool hasDetectionUpdates(int timeout) const;
  bool hasGeometryUpdates() const;

  void setFieldLimit(FieldAreas::FieldArea fieldLimit) {
    _fieldLimit = fieldLimit;
  }
  FieldAreas::FieldArea fieldLimit() const { return _fieldLimit; }

  QString name();

protected:
  // Robot tracker (for robots without id)
  RobotTracker _robotTracker;

  // Backbone connection (sensor)
  Sensor *_sensor;

  // Server index info
  static const quint8 _blueTeamIndex = Colors::BLUE;     // 0
  static const quint8 _yellowTeamIndex = Colors::YELLOW; // 1

  // Objects (final vision objects)
  QHash<int, QHash<int, Robot *>> _objRobots; // color -> id -> robot
  Ball *_objBall;

  // Multi objects filtering
  QHash<int, QHash<int, MultiObjectFilter *>> _multiFilterRobots;
  MultiObjectFilter *_multiFilterBall;

  // Sync
  mutable QSemaphore _newDetectionUpdates;
  mutable QSemaphore _newGeometryUpdates;

  // Internal
  FieldAreas::FieldArea _fieldLimit;
  bool _debugDetection;
  bool _debugGeometry;

  bool _writeLogs;

private:
  void initialization();
  void finalization();
};

#endif // EYEUPDATER_H
