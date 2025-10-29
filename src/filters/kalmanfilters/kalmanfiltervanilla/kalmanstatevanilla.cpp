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

#include "kalmanstatevanilla.h"

KalmanStateVanilla::KalmanStateVanilla() {
  _state.setZero(); // Replaces setSize(4, 1) with Eigen's zero initialization
}

QPair<float, float> KalmanStateVanilla::getPosition() const {
  // Use Eigen's (row) accessor and cast to float for the QPair
  return QPair<float, float>((float)_state(0), (float)_state(1));
}

QPair<float, float> KalmanStateVanilla::getVelocity() const {
  // Use Eigen's (row) accessor and cast to float for the QPair
  return QPair<float, float>((float)_state(2), (float)_state(3));
}

Eigen::Vector4d &KalmanStateVanilla::matrix() { return _state; }

void KalmanStateVanilla::setPosition(float valueX, float valueY) {
  // Use Eigen's (row) accessor
  _state(0) = valueX;
  _state(1) = valueY;
}

void KalmanStateVanilla::setVelocity(float valueX, float valueY) {
  // Use Eigen's (row) accessor
  _state(2) = valueX;
  _state(3) = valueY;
}
