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

#include "eyeclient.h"
#include <iostream>
#include <src/entity/eyeupdater/eyeupdater.hh>

QString EyeClient::name() { return "EyeClient"; }

EyeClient::EyeClient(int visionPort) {
  _visionPort = visionPort;

  // Create RoboCupSSLClient to listen to vision packets
  _vision = new RoboCupSSLClient(_visionPort);

  // Loop time, disabled
  this->setLoopTime(0);

  _hasDetectionUpdate = false;
  _hasGeometryUpdate = false;

  _freqDetectionTimer.start();
}

EyeClient::~EyeClient() { delete _vision; }

void EyeClient::initialization() {
  _portMutex.lock();

  // Vision system connection (grSim / ssl-vision)
  if (_vision->open(true))
    std::cout << ">> WREye: Listening to vision system on port " << _visionPort
              << ".\n";
  else {
    cout << ">> WREye: [ERROR] Cannot listen to vision system on port "
         << _visionPort << ".\n";
    this->stopRunning();
    _portMutex.unlock();
    return;
  }

  _portMutex.unlock();
}

void EyeClient::finalization() { _vision->close(); }

bool EyeClient::hasDetectionUpdate() {
  bool retn = _hasDetectionUpdate;
  _hasDetectionUpdate = false;
  return retn;
}

bool EyeClient::hasGeometryUpdate() {
  bool retn = _hasGeometryUpdate;
  _hasGeometryUpdate = false;
  return retn;
}

void EyeClient::setVisionPort(int visionPort) {
  _portMutex.lock();
  _visionPort = visionPort;

  // Stop thread
  this->terminate();
  this->wait();

  // Delete old
  _vision->close();
  delete _vision;
  _vision = NULL;

  // Create new
  _vision = new RoboCupSSLClient(_visionPort);

  // Restart thread
  this->start();
  _portMutex.unlock();
}

float EyeClient::fpsDetection() {
  float fps = 0;

  _fpsMutex.lock();

  // Check last packet reception time
  _freqDetectionTimer.stop();
  if (_freqDetectionTimer.timemsec() > CLIENT_DISCONNECTED_TIME) {
    _fpsDetection.clear();
    _fpsGeometry.clear();
  }

  // Calc frequency
  int size = _fpsDetection.size();
  for (int i = 0; i < size; i++)
    fps += _fpsDetection.at(i);

  _fpsMutex.unlock();

  return (size == 0) ? 0 : fps / size;
}

float EyeClient::fpsGeometry() {
  float fps = 0;

  _fpsMutex.lock();

  // Check last packet reception time
  _freqDetectionTimer.stop();
  if (_freqDetectionTimer.timemsec() > CLIENT_DISCONNECTED_TIME) {
    _fpsDetection.clear();
    _fpsGeometry.clear();
  }

  // Calc frequency
  int size = _fpsGeometry.size();
  for (int i = 0; i < size; i++)
    fps += _fpsGeometry.at(i);

  _fpsMutex.unlock();

  return (size == 0) ? 0 : fps / size;
}
