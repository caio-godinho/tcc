#include "src/filters/kalmanfilters/robotskalmanfilter.h"
#include "src/filters/kalmanfilters/extended/extendedkalmanfilter.h"
#include "src/filters/kalmanfilters/kalmanfilter.h"
#include "src/filters/kalmanfilters/kalmanfilter2d/kalmanfilter2d.h"
#include "src/filters/kalmanfilters/kalmanfiltervanilla/kalmanfiltervanilla.h"
#include <memory>
#include <qlogging.h>
#include <qloggingcategory.h>

Q_LOGGING_CATEGORY(ROBOTSKALMANFILTER, "[ROBOTSKALMANFILTER]")

RobotsKalmanFilter::RobotsKalmanFilter() {}
RobotsKalmanFilter::~RobotsKalmanFilter() {}

void RobotsKalmanFilter::initializeFrameKalmanFilters(const int sensorId) {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};

  for (EyeTeam::Color color : teamColors) {
    // Reserve a fixed memory space for better perfomance
    _robotsKalmanFilters[sensorId][color].reserve(MAX_NUM_IDS);
    for (int robotID = 0; robotID < MAX_NUM_IDS; robotID++) {
      // use shared pointer because qhash demands it
      _robotsKalmanFilters[sensorId][color][robotID] =
          // std::make_shared<ExtendedKalmanFilter>();
          // std::make_shared<KalmanFilter2D>();
          std::make_shared<KalmanFilterVanilla>();

      // qInfo(ROBOTSKALMANFILTER) << "ROBOTS CREATED";
    }
  }
}

void RobotsKalmanFilter::updateRobotsKalmanFilter(
    const int sensorId, QMap<EyeTeam::Color, EyeTeam> &rawTeams,
    QMap<EyeTeam::Color, EyeTeam> &trackedTeams) {

  if (!_robotsKalmanFilters.contains(sensorId)) {
    initializeFrameKalmanFilters(sensorId);
  }

  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  for (EyeTeam::Color color : teamColors) {
    QHash<int, Robot> &trackedRobots = trackedTeams[color].getRobots();
    const QHash<int, Robot> &rawRobots = rawTeams[color].getRobots();

    for (Robot &trackedRobot : trackedRobots) {
      std::shared_ptr<KalmanFilter> trackedRobotKalman =
          _robotsKalmanFilters[sensorId][color][trackedRobot.getRobotId()];

      /* If robot is in raw and tracked teams
       * -> iterate (use sensor data)
       *  */
      if (rawRobots.contains(trackedRobot.getRobotId())) {
        Robot rawRobot = rawRobots[trackedRobot.getRobotId()];
        trackedRobotKalman->iterate(rawRobot.getPosition(),
                                    rawRobot.getOrientation());
      }
      /* If robot is in the tracked but not in the raw team
       * -> predict (no sensor data)
       *  */
      else {
        trackedRobotKalman->predict();
      }

      trackedRobot.setPosition(trackedRobotKalman->getPosition());
      trackedRobot.setVelocity(trackedRobotKalman->getVelocity());
      trackedRobot.setOrientation(trackedRobotKalman->getOrientation());
      // qInfo(ROBOTSKALMANFILTER) << sensorId << " " <<
      // trackedRobot.getRobotId()
      //                           << " " << trackedRobot.getPosition().x() << "
      //                           "
      //                           << trackedRobot.getPosition().y();
      // trackedRobot.setPosition(Position(true, 0.0f, 0.0f, 0.0f));
    }
  }
}
