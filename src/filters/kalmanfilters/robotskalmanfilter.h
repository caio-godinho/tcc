#pragma once

#include "src/filters/kalmanfilters/kalmanfilter.h"
#include "src/worldstate/eyeteam.h"
#include <memory>
#include <qhash.h>
#include <qmap.h>

class RobotsKalmanFilter {
public:
  RobotsKalmanFilter();
  ~RobotsKalmanFilter();

  void updateRobotsKalmanFilter(const int sensorId,
                                QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                                QMap<EyeTeam::Color, EyeTeam> &trackedTeams);

private:
  void initializeFrameKalmanFilters(const int sensorId);

  /* For each sensor (source of frames), there are kalman filters for all robots
   of all teams */
  // Use shared pointer because qhash demands it
  QHash<int, QMap<EyeTeam::Color, QHash<int, std::shared_ptr<KalmanFilter>>>>
      _robotsKalmanFilters;
};
