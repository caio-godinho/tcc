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

#pragma once

#include "../kalmanfilter2d/matrix.h"
#include "kalmanstatevanilla.h"
#include "src/filters/kalmanfilters/kalmanfilter.h"
#include "src/utils/wrtimer.h"
#include <GEARSystem/gearsystem.hh>

class KalmanFilterVanilla : public KalmanFilter {
private:
  KalmanStateVanilla _State;             // _Theta;
  Matrix _P;                             // _Ptheta;
  const Matrix _I = Matrix::identity(4); // Identity 4x4
  bool _hasInitialState;
  bool _initialState2;
  WRTimer _timer;
  Matrix _A, // Transition state matrix
      _C,    //
      _Q,    // Estimate noise
      _B,    // Control matrix
      _R;    // Measurement variance

  void updateMatrices(const double dt);
  Angle _rawOrientation;

public:
  KalmanFilterVanilla();
  ~KalmanFilterVanilla();
  QString name();
  void predict();
  void iterate(const Position &pos, const Angle &ori);
  Position getPosition() const;
  Velocity getVelocity() const;
  Angle getOrientation() const;
};
