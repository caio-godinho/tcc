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

#include "kalmanfiltervanilla.h"
#include <Eigen/Dense> // Make sure Eigen is included
#include <iostream>

// float x_pvv = 1.0;
// float x_rvv = 0.0005193694337851728;
// float x_sigma_avv = 0.01;
//
// float y_pvv = 1.0;
// float y_rvv = 0.000659888559858425;
// float y_sigma_avv = 0.01;
//
// float theta_pvv = 1.0;
// float theta_rvv = 0.004657985774293664;
// float theta_sigma_avv = 0.01;
float x_pv = 1.0;
float x_rv = 0.00042000000000008697;
float x_sigma_av = 0.01;

float y_pv = 1.0;
float y_rv = 0.0003009999999999957;
float y_sigma_av = 0.01;

float theta_pv = 1.0;
float theta_rv = 0.00042000000000008697;
float theta_sigma_av = 0.01;

QString KalmanFilterVanilla::name() { return "vanilla"; }

void KalmanFilterVanilla::updateMatrices(const double dt) {
  // Update B with time (T) using Eigen's (row, col) accessor
  _B(0, 2) = dt;
  _B(1, 3) = dt;

  // Take control output as current velocity

  /// Time update / PREDICT
  // Project state ahead
  // Eigen's syntax for matrix math is the same
  // TODO: Substituir _B*_State.matrix() pelo _B*_U (vindo do controle)
  _State.matrix() = _A * _State.matrix() + _B * _State.matrix();

  // Update Q with time (T)
  // Use Eigen's (row, col) accessor

  // TODO: como calcular a matriz _Q de forma mais eficiente e mais correta
  /* ... (original Q matrix commented out) ... */

  _Q(0, 0) = pow(dt, 2);
  _Q(0, 1) = 0;
  _Q(0, 2) = dt;
  _Q(0, 3) = 0;
  _Q(1, 0) = 0;
  _Q(1, 1) = pow(dt, 2);
  _Q(1, 2) = 0;
  _Q(1, 3) = dt;
  _Q(2, 0) = dt;
  _Q(2, 1) = 0;
  _Q(2, 2) = 1;
  _Q(2, 3) = 0;
  _Q(3, 0) = 0;
  _Q(3, 1) = dt;
  _Q(3, 2) = 0;
  _Q(3, 3) = 1;

  _Q *= pow(x_sigma_av, 2); // This syntax is the same in Eigen

  // Project the error covariance ahead
  //_Px = _A*_Px*_A.transposed() + _Q;
  _P = _P +
       _Q; // _A sendo identidade nao precisa gastar processamento multiplicando
}

KalmanFilterVanilla::KalmanFilterVanilla() {
  // Initialize matrices using Eigen's methods
  _A.setIdentity(); // Replaces Matrix::identity(4)

  _B.setZero();   // Replaces Matrix::diag(4, 0)
  _B(0, 2) = 1.0; // Use (row, col) accessor
  _B(1, 3) = 1.0;
  /*
      0 0 1 0                        0 0 dt 0
      0 0 0 1   after iteration ->   0 0 0 dt
      0 0 0 0                        0 0 0 0
      0 0 0 0                        0 0 0 0
  */

  // _C is 2x4, fixed-size type, no setSize needed
  _C.setZero();
  _C(0, 0) = 1.0;
  _C(1, 1) = 1.0;
  // _C(0, 1) = 0; // Already zero
  // _C(1, 0) = 0; // Already zero
  /*
      1 0 0 0
      0 1 0 0    (observation model, posx posy)
  */

  // _R is 2x2. Replaces Matrix::diag(2, pow(x_rv, 2))
  _R.setZero();
  _R(0, 0) = pow(x_rv, 2);
  _R(1, 1) = pow(x_rv, 2); // Assuming this was the intent of diag
  /*
      r2 0
      0 r2
  */

  _P.setIdentity(); // Replaces Matrix::identity(4)

  _Q.setZero(); // Replaces _Q.setSize(4, 4)

  _initialState2 = false;
  _timer.start();
}

KalmanFilterVanilla::~KalmanFilterVanilla() {}

void KalmanFilterVanilla::predict() {
  _timer.stop();
  const double dt = _timer.timesec();
  std::cout << "dt: " << dt << "\n";
  _timer.start();

  if (_hasInitialState == false) {
    return;
  }

  updateMatrices(dt);
}

void KalmanFilterVanilla::iterate(const Position &pos, const Angle &ori) {
  _rawOrientation = ori;

  if (pos.isUnknown()) {
    return this->predict();
  }

  if (_hasInitialState == false) {
    _State.setPosition(pos.x(), pos.y());
    _hasInitialState = true;
    return;
  }

  if (_initialState2 == false) {
    _timer.stop();
    const double dt = _timer.timesec();
    _timer.start();
    _State.setVelocity((pos.x() - _State.getPosition().first) / dt,
                       (pos.y() - _State.getPosition().second) / dt);
    _State.setPosition(pos.x(), pos.y());
    _initialState2 = true;
    return;
  }

  this->predict();

  /// Measurement update / CORRECT
  // Compute the Kalman gain
  // Use .transpose() and .inverse()
  auto denominatorMatrix = (_C * _P * _C.transpose() + _R).inverse();

  // The Kalman gain K is 4x2
  Eigen::Matrix<double, 4, 2> K = _P * _C.transpose() * denominatorMatrix;

  // The measurement vector z is 2x1
  Eigen::Vector2d measurement;
  measurement(0) = pos.x(); // Use (row) accessor
  measurement(1) = pos.y();

  // Update estimate with measurement Zk
  // Syntax is identical
  _State.matrix() =
      _State.matrix() + K * (measurement - (_C * _State.matrix()));

  // Update the error covariance
  // Syntax is identical
  _P = (_I - K * _C) * _P;
}

Position KalmanFilterVanilla::getPosition() const {
  return Position(true, _State.getPosition().first, _State.getPosition().second,
                  0.0);
}

Velocity KalmanFilterVanilla::getVelocity() const {
  return Velocity(true, _State.getVelocity().first,
                  _State.getVelocity().second);
}
Angle KalmanFilterVanilla::getOrientation() const {
  // The vanilla algorithm does not consider the robot angle
  return _rawOrientation;
}
