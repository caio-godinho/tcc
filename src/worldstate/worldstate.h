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
#include <QList>
#include <QMap>
#include <qlist.h>
#include <src/worldstate/ball.h>
#include <src/worldstate/eyeteam.h>

class WorldState {
public:
  WorldState();
  ~WorldState();

  QMap<EyeTeam::Color, EyeTeam> *getRawRobotsTeamsMutable();
  EyeTeam *getRawRobotsTeamMutable(EyeTeam::Color color);
  EyeTeam *getRawRobotsTeam(EyeTeam::Color color); // Const overload

  QMap<EyeTeam::Color, EyeTeam> *getTrackedRobotsTeamsMutable();
  EyeTeam *getTrackedRobotsTeamMutable(EyeTeam::Color color);
  EyeTeam *getTrackedRobotsTeam(EyeTeam::Color color); // Const overload

  const QList<Ball> &getRawBalls() const;
  QList<Ball> *getRawBallsMutable();

  const QList<Ball> &getTrackedBalls() const;
  QList<Ball> *getTrackedBallsMutable();

  void setRawRobotsTeam(EyeTeam::Color color, EyeTeam &rawTeam);
  void setTrackedRobotsTeam(EyeTeam::Color color, EyeTeam &trackedTeam);
  void setRawBalls(QList<Ball> balls);
  void setTrackedBalls(QList<Ball> balls);

private:
  // Lists containing robots unfiltered by the noise, loss and multi-robot
  // filters
  QMap<EyeTeam::Color, EyeTeam> _rawRobotsTeam;
  // List containing balls unfiltered by the noise and loss filters
  QList<Ball> _rawBalls;

  // Lists containing filtered robots to be tracked by the Kalman Filter
  QMap<EyeTeam::Color, EyeTeam> _trackedRobotsTeam;
  // List containing filtered balls to be tracked by the Kalman Filter
  QList<Ball> _trackedBalls;
};

#endif // WORLDSTATE_H
