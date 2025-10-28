// /***
//  * Warthog Robotics
//  * University of Sao Paulo (USP) at Sao Carlos
//  * http://www.warthog.sc.usp.br/
//  *
//  * This file is part of WREye project.
//  *
//  * This program is free software: you can redistribute it and/or modify
//  * it under the terms of the GNU General Public License as published by
//  * the Free Software Foundation, either version 3 of the License, or
//  * (at your option) any later version.
//  *
//  * This program is distributed in the hope that it will be useful,
//  * but WITHOUT ANY WARRANTY; without even the implied warranty of
//  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  * GNU General Public License for more details.
//  *
//  * You should have received a copy of the GNU General Public License
//  * along with this program.  If not, see <http://www.gnu.org/licenses/>.
//  ***/
//
// #include "kalmanfilter2d.h"
//
// // float x_p = 1.0;
// // float x_r = 0.0005193694337851728;
// // float x_sigma_a = 0.01;
// //
// // float y_p = 1.0;
// // float y_r = 0.000659888559858425;
// // float y_sigma_a = 0.01;
// //
// // float theta_p = 1.0;
// // float theta_r = 0.004657985774293664;
// // float theta_sigma_a = 0.01;
// float x_p = 1.0;
// float x_r = 0.00042000000000008697;
// float x_sigma_a = 0.01;
//
// float y_p = 1.0;
// float y_r = 0.0003009999999999957;
// float y_sigma_a = 0.01;
//
// float theta_p = 1.0;
// float theta_r = 0.00042000000000008697;
// float theta_sigma_a = 0.01;
//
// QString KalmanFilter2D::name() { return "KalmanFilter2D"; }
//
// KalmanFilter2D::KalmanFilter2D() {
//   _has1stPosition = _has2ndPosition = false;
//
//   // Initialize state matrices
//   _Px = Matrix::diag(3, x_p);
//   _Py = Matrix::diag(3, y_p);
//
//   // Initialize model matrices
//   _A = Matrix::identity(3);
//
//   _H.setSize(1, 3);
//   _H.set(0, 0, 1);
//
//   _Qx.setSize(3, 3);
//   _Qy.setSize(3, 3);
//
//   _Rx.setSize(1, 1);
//   _Rx.set(0, 0, pow(x_r, 2));
//
//   _Ry.setSize(1, 1);
//   _Ry.set(0, 0, pow(y_r, 2));
//   _timer.start();
// }
//
// void KalmanFilter2D::updateMatrices(const float T) {
//   // Update A with time (T)
//   _A.set(0, 1, T);
//   _A.set(0, 2, pow(T, 2) / 2);
//   _A.set(1, 2, T);
//
//   /// Time update / PREDICT
//   // Project state ahead
//   _X.matrix() = _A * _X.matrix();
//   _Y.matrix() = _A * _Y.matrix();
//
//   // Update Q with time (T)
//   _Qx.set(0, 0, pow(T, 4) / 4);
//   _Qx.set(0, 1, pow(T, 3) / 2);
//   _Qx.set(0, 2, pow(T, 2) / 2);
//   _Qx.set(1, 0, pow(T, 3) / 2);
//   _Qx.set(1, 1, pow(T, 2));
//   _Qx.set(1, 2, T);
//   _Qx.set(2, 0, pow(T, 2) / 2);
//   _Qx.set(2, 1, T);
//   _Qx.set(2, 2, 1);
//   _Qx *= pow(x_sigma_a, 2);
//
//   _Qy.set(0, 0, pow(T, 4) / 4);
//   _Qy.set(0, 1, pow(T, 3) / 2);
//   _Qy.set(0, 2, pow(T, 2) / 2);
//   _Qy.set(1, 0, pow(T, 3) / 2);
//   _Qy.set(1, 1, pow(T, 2));
//   _Qy.set(1, 2, T);
//   _Qy.set(2, 0, pow(T, 2) / 2);
//   _Qy.set(2, 1, T);
//   _Qy.set(2, 2, 1);
//   _Qy *= pow(y_sigma_a, 2);
//
//   // Project the error covariance ahead
//   _Px = _A * _Px * _A.transposed() + _Qx;
//   _Py = _A * _Py * _A.transposed() + _Qy;
// }
//
// void KalmanFilter2D::iterate(const Position &pos, const Angle &ori) {
//   _rawOrientation = ori;
//
//   // Check if position is known
//   if (pos.isUnknown())
//     return this->predict();
//
//   // Get iteration time
//   _timer.stop();
//   const float T = _timer.timesec();
//   _timer.start();
//
//   // Initial states
//   if (_has1stPosition == false) {
//     _X.setPosition(pos.x());
//     _Y.setPosition(pos.y());
//     _has1stPosition = true;
//     return;
//   }
//   if (_has2ndPosition == false) {
//     _X.setVelocity((pos.x() - _X.getPosition()) / T);
//     _X.setPosition(pos.x());
//     _Y.setVelocity((pos.y() - _Y.getPosition()) / T);
//     _Y.setPosition(pos.y());
//     _has2ndPosition = true;
//     return;
//   }
//
//   updateMatrices(T);
//
//   /// Measurement update / CORRECT
//   // Compute the Kalman gain
//   Matrix Kx = _Px * _H.transposed() *
//               (1 / (_H * _Px * _H.transposed() + _Rx).get(0, 0));
//   Matrix Ky = _Py * _H.transposed() *
//               (1 / (_H * _Py * _H.transposed() + _Ry).get(0, 0));
//
//   // Update estimate with measurement Zk
//   _X.matrix() = _X.matrix() + Kx * (pos.x() - (_H * _X.matrix()).get(0, 0));
//   _Y.matrix() = _Y.matrix() + Ky * (pos.y() - (_H * _Y.matrix()).get(0, 0));
//
//   // Update the error covariance
//   const Matrix I = Matrix::identity(3);
//   _Px = (I - Kx * _H) * _Px;
//   _Py = (I - Ky * _H) * _Py;
// }
//
// void KalmanFilter2D::predict() {
//   // Get iteration time
//   _timer.stop();
//   const float T = _timer.timemsec() * 1E-3;
//   _timer.start();
//
//   // Check initial states, if do not have, quit. cannot make prevision...
//   if (_has1stPosition == false || _has2ndPosition == false) {
//     return;
//   }
//
//   updateMatrices(T);
// }
//
// Position KalmanFilter2D::getPosition() const {
//   return Position(true, _X.getPosition(), _Y.getPosition(), 0.0);
// }
//
// Velocity KalmanFilter2D::getVelocity() const {
//   return Velocity(true, _X.getVelocity(), _Y.getVelocity());
// }
//
// Velocity KalmanFilter2D::getAcceleration() const {
//   return Velocity(true, _X.getAcceleration(), _Y.getAcceleration());
// }
//
// Angle KalmanFilter2D::getOrientation() const {
//   // The vanilla algorithm does not consider the robot angle
//   return _rawOrientation;
// }
