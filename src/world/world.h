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

#ifndef EYEWORLD_H
#define EYEWORLD_H

#include <3rdparty/proto/messages_robocup_ssl_detection.pb.h>
#include <qhash.h>
#include <qlist.h>
#include <src/utils/color.hh>
#include <src/world/ball.h>
#include <src/world/robot.h>

class EyeWorld {
public:
  EyeWorld();
  ~EyeWorld();

private:
  QHash<Colors::Color, QList<Robot>> _rawRobots; // color -> robots list
  QList<Ball> _rawBalls;

  QHash<Colors::Color, QList<Robot>> _trackedRobots; // color -> robots list
  QList<Ball> _trackedBalls;
};

#endif // EYEWORLD.H
