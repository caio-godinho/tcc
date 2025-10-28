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

#ifndef KALMANFILTER2D_H
#define KALMANFILTER2D_H

#include "kalmanstate.h"
#include "matrix.h"
#include "src/filters/kalmanfilters/kalmanfilter.h"
#include "src/utils/wrtimer.h"
#include <GEARSystem/gearsystem.hh>

class KalmanFilter2D : public KalmanFilter {
private:
  WRTimer _timer;

  // Initial state
  bool _has1stPosition, _has2ndPosition;

  // State and covariance matrices
  KalmanState _X, _Y;
  Matrix _Px, _Py;

  // Model
  Matrix _A;
  Matrix _H;
  Matrix _Qx;
  Matrix _Qy;
  Matrix _Rx;
  Matrix _Ry;

  // Private methods
  void updateMatrices(const float T);

  Angle _rawOrientation;

public:
  KalmanFilter2D();
  QString name();

  void iterate(const Position &pos, const Angle &ori);
  void predict();
  Position getPosition() const;
  Velocity getVelocity() const;
  Velocity getAcceleration() const;
  Angle getOrientation() const;
};

#endif // KALMANFILTER2D_H
