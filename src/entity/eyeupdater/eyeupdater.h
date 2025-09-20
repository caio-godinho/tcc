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

#ifndef EYEUPDATER_H
#define EYEUPDATER_H

#include <3rdparty/proto/messages_robocup_ssl_detection.pb.h>
#include <qcontainerfwd.h>
#include <qlist.h>
#include <src/entity/entity.hh>
#include <src/entity/eyeclient/ssleyeclient.h>
#include <src/worldstate/worldstate.h>

class EyeUpdater : public Entity {
public:
  EyeUpdater(SSLEyeClient *eyeClient);
  ~EyeUpdater();

  QString name();

  const WorldState &getWorldState() const;

private:
  void initialization(); // Called on the beginning of the run() method
  void finalization();   // Called on the end of the run() method
  void loop();           // Called on the run() method

  void updateRawWorld();
  void printWorldState(); // For debugging

  WorldState _worldstate;
  SSLEyeClient *_eyeClient;
  QList<SSL_DetectionFrame> _camerasCurrFrames;
};

#endif // EYEUPDATER.H
