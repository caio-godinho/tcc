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

#include "include/gui/eyeviewguiupdater.h"
#include "include/entity/eyeupdater/eyeupdater.h"
#include "include/gui/soccerview/soccerview.h"
#include "include/worldstate/eyeteam.h"
#include <GEARSystem/Types/velocity.hh>
#include <qlist.h>
#include <qloggingcategory.h>
#include <qmap.h>

using namespace EyeGUI;

Q_LOGGING_CATEGORY(EYEGUI, "[EYEGUI]")

QString EyeViewUpdater::name() { return "EyeViewUpdater"; }

EyeViewUpdater::EyeViewUpdater(EyeUpdater *eyeUpdater, GLSoccerView *view) {
  _eyeUpdater = eyeUpdater;
  _view = view;

  // Loop time, disabled
  this->setLoopTime(0);
}

EyeViewUpdater::~EyeViewUpdater() {}

void EyeViewUpdater::initialization() {}

void EyeViewUpdater::loop() {

  // Check if EyeUpdater has new detection updates
  if (_eyeUpdater->hasDetectionUpdates(VIEW_RESETTIME)) {
    // qCDebug(EYEGUI) << "Has Detection";
    // TODO: Get tracked objects instead of raw ones
    // Get objects from EyeUpdater
    QMap<EyeTeam::Color, const EyeTeam *> teams;
    EyeTeam::Color blue = EyeTeam::Color::BLUE;
    EyeTeam::Color yellow = EyeTeam::Color::YELLOW;
    teams[blue] = _eyeUpdater->getWorldState().getRawRobotsTeam(blue);
    teams[yellow] = _eyeUpdater->getWorldState().getRawRobotsTeam(yellow);

    // TODO: Get list of Balls instead of just one, in case there are more balls
    // in field
    const Ball *objBall;
    const Ball unknownBall =
        Ball(0.0f, Position(false, 0, 0, 0), Velocity(false, 0, 0), 0);
    if (_eyeUpdater->isRawBallListEmpty()) {
      objBall = &unknownBall;
    } else {
      objBall = &_eyeUpdater->getRawBallObject();
    }

    // Update detection view
    _view->updateDetection(teams, objBall);

  } else {
    // Clear detection view
    _view->clearDetectionView();
  }

  // Check if EyeUpdater has new detection updates
  if (_eyeUpdater->hasGeometryUpdates()) {

    // Get field geometry from EyeUpdater
    SSL_GeometryFieldSize fieldGeometry = _eyeUpdater->getFieldGeometry();

    // Update detection view
    _view->updateFieldGeometry(fieldGeometry);
  }
}

void EyeViewUpdater::finalization() {}
