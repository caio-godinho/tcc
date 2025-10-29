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

#include <Eigen/Dense>
#include <GEARSystem/gearsystem.hh>

// State Vector related defines
#define EKF_NUM_STATES 6
#define EKF_POS_X_INDEX 0
#define EKF_POS_Y_INDEX 1
#define EKF_THETA_INDEX 2 // Robot orientation angle
#define EKF_VEL_X_INDEX 3
#define EKF_VEL_Y_INDEX 4
#define EKF_OMEGA_INDEX 5 // Angular velocity
#define EKF_NUM_MEASUREMENTS 3

class ExtendedKalmanState {
public:
  ExtendedKalmanState();

  void setPositionX(float value);
  void setPositionY(float value);
  void setOrientation(float value);
  void setVelocityX(float value);
  void setVelocityY(float value);
  void setOmega(float value);
  void setAngDist(float currMeasuredAngle, float prevEstimatedAngle);

  float getPositionX() const;
  float getPositionY() const;
  float getOrientation() const;
  float getVelocityX() const;
  float getVelocityY() const;
  float getOmega() const;
  float getAngDist() const;

  Eigen::Vector<float, EKF_NUM_STATES> &matrix();
  const Eigen::Vector<float, EKF_NUM_STATES> &matrix() const; // const-overload

private:
  // Changed from VectorXf to a fixed-size vector
  Eigen::Vector<float, EKF_NUM_STATES> _state;

  // Auxiliary variable to help dealing with discontinuities in orientation
  // angle variation. It represents the closest distance between the current
  // angle orientation measured and the previous one estimated.
  float _angDist;
};
