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

#ifndef WORLDSTATE_H
#define WORLDSTATE_H

#include <3rdparty/proto/messages_robocup_ssl_detection.pb.h>
#include <GEARSystem/Types/team.hh>
#include <QList>
#include <QMap>
#include <qlist.h>
#include <src/utils/color.hh>
#include <src/worldstate/ball.h>

class WorldState {
public:
  WorldState();
  ~WorldState();

  const QList<SSL_DetectionRobot> getRawRobotsList(Color color) const;
  const Team getTrackedRobotsTeam(Color color) const;

  void setRawRobotsList(Color color, QList<SSL_DetectionRobot> rawList);
  void setTrackedRobotsTeam(Color color, Team trackedTeam);

private:
  // Lists containing robots unfiltered by the noise, loss and multi-robot
  // filters
  QMap<Color, QList<SSL_DetectionRobot>> _rawRobotsList;
  // List containing balls unfiltered by the noise and loss filters
  QList<Ball> _rawBalls;

  // Lists containing filtered robots to be tracked by the Kalman Filter
  QMap<Color, Team> _trackedRobotsTeam;
  // List containing filtered balls to be tracked by the Kalman Filter
  QList<Ball> _trackedBalls;
};

#endif // WORLDSTATE_H
