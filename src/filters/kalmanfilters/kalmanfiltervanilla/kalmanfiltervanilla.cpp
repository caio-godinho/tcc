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
  // Update B with time (T)
  _B.set(0, 2, dt);
  _B.set(1, 3, dt);

  // Take control output as current velocity

  /// Time update / PREDICT
  // Project state ahead

  // TODO: Substituir _B*_State.matrix() pelo _B*_U (vindo do controle)
  _State.matrix() = _A * _State.matrix() + _B * _State.matrix();

  // Update Q with time (T)

  // TODO: como calcular a matriz _Q de forma mais eficiente e mais correta
  /*_Q.set(0, 0, pow(dt,4)/4);
  _Q.set(0, 1, pow(dt,4)/4);
  _Q.set(0, 2, pow(dt,3)/2);
  _Q.set(0, 3, pow(dt,3)/2);
  _Q.set(1, 0, pow(dt,3)/2);
  _Q.set(1, 1, pow(dt,3)/2);
  _Q.set(1, 2, pow(dt,2));
  _Q.set(1, 3, pow(dt,2));
  _Q.set(2, 0, pow(dt,2)/2);
  _Q.set(2, 1, pow(dt,2)/2);
  _Q.set(2, 2, dt);
  _Q.set(2, 3, dt);
_Q.set(3, 0, dt);
_Q.set(3, 1, dt);
_Q.set(3, 2, 1);
_Q.set(3, 3, 1);*/

  _Q.set(0, 0, pow(dt, 2));
  _Q.set(0, 1, 0);
  _Q.set(0, 2, dt);
  _Q.set(0, 3, 0);
  _Q.set(1, 0, 0);
  _Q.set(1, 1, pow(dt, 2));
  _Q.set(1, 2, 0);
  _Q.set(1, 3, dt);
  _Q.set(2, 0, dt);
  _Q.set(2, 1, 0);
  _Q.set(2, 2, 1);
  _Q.set(2, 3, 0);
  _Q.set(3, 0, 0);
  _Q.set(3, 1, dt);
  _Q.set(3, 2, 0);
  _Q.set(3, 3, 1);

  _Q *= pow(x_sigma_av, 2);

  // Project the error covariance ahead
  //_Px = _A*_Px*_A.transposed() + _Q;
  _P = _P +
       _Q; // _A sendo identidade nao precisa gastar processamento multiplicando
}

KalmanFilterVanilla::KalmanFilterVanilla() {
  _A = Matrix::identity(4);

  _B = Matrix::diag(4, 0);
  _B.set(0, 2, 1);
  _B.set(1, 3, 1);
  /*
      0 0 1 0                        0 0 dt 0
      0 0 0 1   after iteration ->   0 0 0 dt
      0 0 0 0                        0 0 0 0
      0 0 0 0                        0 0 0 0
  */

  //_C = Matrix::identity(4);
  //_C.set(2, 2, 0);
  //_C.set(3, 3, 0);
  /*
      1 0 0 0
      0 1 0 0
      0 0 0 0
      0 0 0 0
  */

  _C.setSize(2, 4);
  _C.set(0, 0, 1);
  _C.set(1, 1, 1);
  _C.set(0, 1, 0);
  _C.set(1, 0, 0);
  /*
      1 0 0 0
      0 1 0 0    (observation model, posx posy)
  */

  /*_R = Matrix::diag(4, pow(r, 2)); //pow(KalmanConstants::r,
  2)); _R.set(0, 2, pow(r, 4)/2); _R.set(1, 3,
  pow(r, 4)/2); _R.set(3, 3, pow(KalmanConstants::r, 4)/2);
  _R.set(2, 2, pow(r, 4)/2);
  _R.set(2, 0, pow(r, 2));
  _R.set(3, 1, pow(r, 2));*/

  _R = Matrix::diag(2, pow(x_rv, 2));
  /*
      r2 0
      0 r2

  */

  //_P = Matrix::diag(4, p);
  _P = Matrix::identity(4);

  _Q.setSize(4, 4);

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
  auto denominatorMatrix = (_C * _P * _C.transposed() + _R).inverse();
  // Matrix denominatorMatrix;

  // if (denominatorMatrix == std::nullopt) { // denominator is not invertible
  // }

  // Matrix K = _P*_C.transposed() * (1/(_C*_P*_C.transposed() + _R).get(0, 0));
  Matrix K = _P * _C.transposed() * (denominatorMatrix.value());

  Matrix measurement;
  measurement.setSize(2, 1);
  measurement.set(0, 0, pos.x());
  measurement.set(1, 0, pos.y());
  // Update estimate with measurement Zk
  _State.matrix() =
      _State.matrix() + K * (measurement - (_C * _State.matrix()));

  // Update the error covariance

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
