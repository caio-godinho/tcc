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

#ifndef KALMANFILTER_H
#define KALMANFILTER_H

#include <GEARSystem/gearsystem.hh>

class KalmanFilter {
public:
  // "= default" tells the compiler to just generate a standard empty destructor
  virtual ~KalmanFilter() = default;

  virtual QString name() = 0;
  virtual void iterate(const Position &pos, const Angle &ori) = 0;
  virtual void predict() = 0;
  virtual Position getPosition() const = 0;
  virtual Velocity getVelocity() const = 0;
  virtual Angle getOrientation() const = 0;
};

#endif
