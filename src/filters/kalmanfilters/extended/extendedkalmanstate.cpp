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

#include "src/filters/kalmanfilters/extended/extendedkalmanstate.h"

ExtendedKalmanState::ExtendedKalmanState()
    : _state(Eigen::Vector<float, EKF_NUM_STATES>::Zero()) {
  _angDist = 0.0f;
}

void ExtendedKalmanState::setPositionX(float value) {
  _state(EKF_POS_X_INDEX) = value;
}

void ExtendedKalmanState::setPositionY(float value) {
  _state(EKF_POS_Y_INDEX) = value;
}

void ExtendedKalmanState::setOrientation(float value) {
  _state(EKF_THETA_INDEX) = value;
}

void ExtendedKalmanState::setVelocityX(float value) {
  _state(EKF_VEL_X_INDEX) = value;
}

void ExtendedKalmanState::setVelocityY(float value) {
  _state(EKF_VEL_Y_INDEX) = value;
}

void ExtendedKalmanState::setOmega(float value) {
  _state(EKF_OMEGA_INDEX) = value;
}

void ExtendedKalmanState::setAngDist(float currMeasuredAngle,
                                     float prevEstimatedAngle) {
  Angle a(true, currMeasuredAngle);
  Angle b(true, prevEstimatedAngle);
  _angDist = Angle::difference(a, b);
}

float ExtendedKalmanState::getPositionX() const {
  return _state(EKF_POS_X_INDEX);
}

float ExtendedKalmanState::getPositionY() const {
  return _state(EKF_POS_Y_INDEX);
}

float ExtendedKalmanState::getOrientation() const {
  return _state(EKF_THETA_INDEX);
}

float ExtendedKalmanState::getVelocityX() const {
  return _state(EKF_VEL_X_INDEX);
}

float ExtendedKalmanState::getVelocityY() const {
  return _state(EKF_VEL_Y_INDEX);
}

float ExtendedKalmanState::getOmega() const { return _state(EKF_OMEGA_INDEX); }

float ExtendedKalmanState::getAngDist() const { return _angDist; }

Eigen::Vector<float, EKF_NUM_STATES> &ExtendedKalmanState::matrix() {
  return _state;
}

const Eigen::Vector<float, EKF_NUM_STATES> &
ExtendedKalmanState::matrix() const {
  return _state;
}
