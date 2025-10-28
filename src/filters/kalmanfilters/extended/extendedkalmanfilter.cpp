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

// Refer to "Improbability Filtering for Rejecting False Positives" for
// implementation explanation

#include "src/filters/kalmanfilters/extended/extendedkalmanfilter.h"
// #include "WREye/const/kalmanconstants.hh"
#include <GEARSystem/Types/angle.hh>
#include <GEARSystem/Types/velocity.hh>
#include <qlogging.h>
#include <qloggingcategory.h>

Q_LOGGING_CATEGORY(EKF, "[EKF]");

// float x_p = 1.0;
// float x_r = 0.0005193694337851728;
// float x_sigma_a = 0.01;
//
// float y_p = 1.0;
// float y_r = 0.000659888559858425;
// float y_sigma_a = 0.01;
//
// float theta_p = 1.0;
// float theta_r = 0.004657985774293664;
// float theta_sigma_a = 0.01;
float x_p = 1.0;
float x_r = 0.00042000000000008697;
float x_sigma_a = 0.01;

float y_p = 1.0;
float y_r = 0.0003009999999999957;
float y_sigma_a = 0.01;

float theta_p = 1.0;
float theta_r = 0.00042000000000008697;
float theta_sigma_a = 0.01;

QString ExtendedKalmanFilter::name() { return "ExtendedKalmanFilter"; }

ExtendedKalmanFilter::ExtendedKalmanFilter() {
  _has1stPosition = _has2ndPosition = false;

  _P.setZero();
  _P(EKF_POS_X_INDEX, EKF_POS_X_INDEX) = x_p;
  _P(EKF_POS_Y_INDEX, EKF_POS_Y_INDEX) = y_p;
  _P(EKF_THETA_INDEX, EKF_THETA_INDEX) = theta_p;

  // Initialize model matrices
  // TODO: insert actuators covariance in A for velocities?
  _A = Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_STATES>::Identity();

  _H.setZero();
  _H(EKF_POS_X_INDEX, EKF_POS_X_INDEX) = 1.0f;
  _H(EKF_POS_Y_INDEX, EKF_POS_Y_INDEX) = 1.0f;
  _H(EKF_THETA_INDEX, EKF_THETA_INDEX) = 1.0f;

  _Q.setZero(); // Will be updated in updateMatrices

  _R.setZero();
  _R(EKF_POS_X_INDEX, EKF_POS_X_INDEX) = pow(x_r, 2);
  _R(EKF_POS_Y_INDEX, EKF_POS_Y_INDEX) = pow(y_r, 2);
  _R(EKF_THETA_INDEX, EKF_THETA_INDEX) = pow(theta_r, 2);

  _timer.start();

  // qInfo(EKF) << "CONSTRUCTED";
}

ExtendedKalmanFilter::~ExtendedKalmanFilter() {}

void ExtendedKalmanFilter::updateMatrices(const float T) {
  // Update A with iteration time (T)
  float v_abs = getVelocity().abs();
  // float v_ang = getVelocity().arg().value();
  float orientation = getOrientation().value();
  float angDiff = Angle::difference(getVelocity().arg(), getOrientation());
  float v_paralel = v_abs * cos(angDiff);
  float v_perpendicular = v_abs * sin(angDiff);
  float c = cos(orientation);
  float s = sin(orientation);
  float tsq = pow(T, 2);

  // Reset A to Identity at the start of update
  // _A = Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_STATES>::Identity();
  _A(EKF_POS_X_INDEX, EKF_VEL_X_INDEX) = T;
  _A(EKF_POS_X_INDEX, EKF_OMEGA_INDEX) =
      -tsq * (v_paralel * s + v_perpendicular * c);
  _A(EKF_POS_Y_INDEX, EKF_VEL_Y_INDEX) = T;
  _A(EKF_POS_Y_INDEX, EKF_OMEGA_INDEX) =
      tsq * (v_paralel * c - v_perpendicular * s);
  _A(EKF_THETA_INDEX, EKF_OMEGA_INDEX) = T;

  _X.setOmega(_X.getAngDist() / T);

  /// Time update / PREDICT_X
  // Project state ahead
  _X.matrix() = _A * _X.matrix();

  // Update Q with time (T)
  /*
   * Q modelling uses acceleration (velocity variation) as noise and
   propagates
   * it through a variance propagation method. It doesn't consider the
   * orientation's influence on the linear movement.
   */
  // TODO: consider the orientation's influence on the linear movement
  float n2 = pow(x_sigma_a, 2) * pow(T, 2);
  float n3 = pow(y_sigma_a, 2) * pow(T, 3) / 2;
  float n4 = pow(theta_sigma_a, 2) * pow(T, 4) / 4;

  _Q.setZero(); // Clear Q before setting new values
  _Q(EKF_POS_X_INDEX, EKF_POS_X_INDEX) = n4;
  _Q(EKF_POS_X_INDEX, EKF_VEL_X_INDEX) = n3;

  _Q(EKF_POS_Y_INDEX, EKF_POS_Y_INDEX) = n4;
  _Q(EKF_POS_Y_INDEX, EKF_VEL_Y_INDEX) = n3;

  _Q(EKF_THETA_INDEX, EKF_THETA_INDEX) = n4;
  _Q(EKF_THETA_INDEX, EKF_OMEGA_INDEX) = n3;

  _Q(EKF_VEL_X_INDEX, EKF_POS_X_INDEX) = n3;
  _Q(EKF_VEL_X_INDEX, EKF_VEL_X_INDEX) = n2;

  _Q(EKF_VEL_Y_INDEX, EKF_POS_Y_INDEX) = n3;
  _Q(EKF_VEL_Y_INDEX, EKF_VEL_Y_INDEX) = n2;

  _Q(EKF_OMEGA_INDEX, EKF_THETA_INDEX) = n3;
  _Q(EKF_OMEGA_INDEX, EKF_OMEGA_INDEX) = n2;

  // Project the error covariance ahead
  _P = _A * _P * _A.transpose() + _Q;
}

void ExtendedKalmanFilter::iterate(const Position &pos, const Angle &ori) {
  _X.setAngDist(ori.value(), _X.getOrientation());
  // std::cout << "angDist: " << _X.getAngDist() << "\n";

  // TODO: É necessário manter isso?
  // if (pos.isUnknown()) {
  //   qInfo(EKF) << "UNKNOWN";
  //   return this->predict();
  // }

  // TODO:TEST
  _timer.stop();
  const float T = _timer.timesec();
  _timer.start();

  // Initial states
  if (_has1stPosition == false) {
    _X.setPositionX(pos.x());
    _X.setPositionY(pos.y());
    _X.setOrientation(ori.value());
    _has1stPosition = true;
    return;
  }
  if (_has2ndPosition == false) {
    _X.setVelocityX((pos.x() - _X.getPositionX()) / T);
    _X.setPositionX(pos.x());
    _X.setVelocityY((pos.y() - _X.getPositionY()) / T);
    _X.setPositionY(pos.y());
    _X.setOrientation(ori.value());
    _X.setOmega(_X.getAngDist() / T);
    _has2ndPosition = true;
    // qInfo(EKF) << "HAS SECOND";
    return;
  }

  // Update matrices that depend on time measurements (A, X, Q and P)
  updateMatrices(T);

  // Compute the Kalman gain
  Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_MEASUREMENTS> K =
      _P * _H.transpose() * (_H * _P * _H.transpose() + _R).inverse();

  // Update estimate with measurement Zk
  Eigen::Vector<float, EKF_NUM_MEASUREMENTS> z;
  z(EKF_POS_X_INDEX) = pos.x();
  z(EKF_POS_Y_INDEX) = pos.y();
  z(EKF_THETA_INDEX) = ori.value();

  _X.matrix() = _X.matrix() + K * (z - (_H * _X.matrix()));

  // Update the error covariance
  const auto I =
      Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_STATES>::Identity();
  _P = (I - K * _H) * _P;
}

void ExtendedKalmanFilter::predict() {
  // Get iteration time
  _timer.stop();
  const float T = _timer.timemsec() * 1E-3;
  _timer.start();

  // Check initial states, if there are none, quit. cannot make prevision...
  if (_has1stPosition == false || _has2ndPosition == false) {
    return;
  }

  updateMatrices(T);
}

Position ExtendedKalmanFilter::getPosition() const {
  return Position(true, _X.getPositionX(), _X.getPositionY(), 0.0f);
}

Velocity ExtendedKalmanFilter::getVelocity() const {
  return Velocity(true, _X.getVelocityX(), _X.getVelocityY());
}

Angle ExtendedKalmanFilter::getOrientation() const {
  return Angle(true, _X.getOrientation());
}

float ExtendedKalmanFilter::getOmega() const { return _X.getOmega(); }
