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

#include "config/constants.h"
#include "src/filters/kalmanfilters/extended/extendedkalmanstate.h"
#include "src/filters/kalmanfilters/kalmanfilter.h"
#include "src/utils/wrtimer.h"
#include <GEARSystem/Types/angle.hh>
#include <GEARSystem/gearsystem.hh>

#include <Eigen/Dense>

class ExtendedKalmanFilter : public KalmanFilter {
private:
  WRTimer _timer;

  // Initial state
  bool _has1stPosition, _has2ndPosition;

  // State and covariance matrices
  ExtendedKalmanState _X;

  // Covariance matrix (P)
  Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_STATES> _P;

  // State transition model (A)
  Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_STATES> _A;

  // Observation model (H)
  Eigen::Matrix<float, EKF_NUM_MEASUREMENTS, EKF_NUM_STATES> _H;

  // Process noise covariance (Q)
  Eigen::Matrix<float, EKF_NUM_STATES, EKF_NUM_STATES> _Q;

  // Measurement noise covariance (R)
  Eigen::Matrix<float, EKF_NUM_MEASUREMENTS, EKF_NUM_MEASUREMENTS> _R;

  // Private methods
  void updateMatrices(const float T);

  float _x_p = Const::KalmanFilter::Extended::x_p;
  float _x_r = Const::KalmanFilter::Extended::x_r;
  float _x_sigma_a = Const::KalmanFilter::Extended::x_sigma_a;

  float _y_p = Const::KalmanFilter::Extended::y_p;
  float _y_r = Const::KalmanFilter::Extended::y_r;
  float _y_sigma_a = Const::KalmanFilter::Extended::y_sigma_a;

  float _theta_p = Const::KalmanFilter::Extended::theta_p;
  float _theta_r = Const::KalmanFilter::Extended::theta_r;
  float _theta_sigma_a = Const::KalmanFilter::Extended::theta_sigma_a;

public:
  ExtendedKalmanFilter();
  ~ExtendedKalmanFilter();

  QString name();

  void iterate(const Position &pos, const Angle &ori);
  void predict();
  Position getPosition() const;
  Velocity getVelocity() const;
  Angle getOrientation() const;
  float getOmega() const;
};
