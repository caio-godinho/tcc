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

KalmanStateVanilla::KalmanStateVanilla() { _state.setSize(4, 1); }

QPair<float, float> KalmanStateVanilla::getPosition() const {
  return QPair<float, float>(_state.get(0, 0), _state.get(1, 0));
}

QPair<float, float> KalmanStateVanilla::getVelocity() const {
  return QPair<float, float>(_state.get(2, 0), _state.get(3, 0));
}

Matrix &KalmanStateVanilla::matrix() { return _state; }

void KalmanStateVanilla::setPosition(float valueX, float valueY) {
  _state.set(0, 0, valueX);
  _state.set(1, 0, valueY);
}

void KalmanStateVanilla::setVelocity(float valueX, float valueY) {
  _state.set(2, 0, valueX);
  _state.set(3, 0, valueY);
}
