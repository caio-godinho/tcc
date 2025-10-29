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

#include "kalmanstatevanilla.h"
#include "src/filters/kalmanfilters/kalmanfilter.h"
#include "src/utils/wrtimer.h"
#include <Eigen/Dense> // Include Eigen
#include <GEARSystem/gearsystem.hh>

// Remove the old matrix.h include
// #include "../kalmanfilter2d/matrix.h"

class KalmanFilterVanilla : public KalmanFilter {
private:
  KalmanStateVanilla _State; // _Theta;

  // Replace Matrix types with specific Eigen types
  Eigen::Matrix4d _P;                                     // _Ptheta;
  const Eigen::Matrix4d _I = Eigen::Matrix4d::Identity(); // Identity 4x4
  bool _hasInitialState;
  bool _initialState2;
  WRTimer _timer;

  Eigen::Matrix4d _A;             // Transition state matrix
  Eigen::Matrix<double, 2, 4> _C; // Observation matrix (2x4)
  Eigen::Matrix4d _Q;             // Estimate noise
  Eigen::Matrix4d _B;             // Control matrix
  Eigen::Matrix2d _R;             // Measurement variance (2x2)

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
