#include "src/filters/lossfilter.h"
#include "src/worldstate/eyeteam.h"
#include <iostream>
#include <qcontainerfwd.h>
#include <qhash.h>

#define LOST_FRAME_COUNTER_THRESHOLD 100
#define BALL_LOST_FRAME_COUNTER_THRESHOLD 100

LossFilter::LossFilter() {}

LossFilter::~LossFilter() {}

// void LossFilter::filter(QMap<EyeTeam::Color, EyeTeam> rawTeams) {}

void LossFilter::initializeLostFrameCounter(int sensorId) {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};

  for (EyeTeam::Color color : teamColors) {
    // Reserve a fixed memory space for better perfomance
    _robotLostFrameCounter[sensorId][color].reserve(MAX_NUM_IDS);
    for (int robotID = 0; robotID < MAX_NUM_IDS; robotID++) {
      _robotLostFrameCounter[sensorId][color].append({robotID, 0});
    }
  }
}

void LossFilter::updateLossFilter(int sensorId,
                                  QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                                  QMap<EyeTeam::Color, EyeTeam> &trackedTeams) {
  if (!_robotLostFrameCounter.contains(sensorId)) {
    initializeLostFrameCounter(sensorId);
  }
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  for (EyeTeam::Color color : teamColors) {
    QHash<int, Robot> &rawRobots = rawTeams[color].getRobots();
    QHash<int, Robot> &trackedRobots = trackedTeams[color].getRobots();
    for (auto &it : _robotLostFrameCounter[sensorId][color]) {
      // std::cout << "Robot ID: " << it.first << " Frame Counter: " <<
      // it.second
      //           << "\n";
      int robotID = it.first;
      int &frameCounter = it.second;
      if (!rawRobots.contains(robotID)) {
        if (frameCounter > 0) {
          (frameCounter)--;
          trackedRobots[robotID].setConfidence(0.0f);
          trackedRobots[robotID].setPositionUnknown();
        } else {
          if (trackedRobots.contains(robotID)) {
            trackedRobots.remove(robotID);
          }
        }
      } else {
        frameCounter = LOST_FRAME_COUNTER_THRESHOLD;
        // If robot was previously lost from sensors but now it is back
        if (trackedRobots[robotID].getPosition().isUnknown()) {
          trackedRobots[robotID].setPositionKnown();
        }
        trackedRobots[robotID].setConfidence(
            rawRobots[robotID].getConfidence());
      }
    }
  }
}
void LossFilter::updateBallLossFilter(const int sensorId, QList<Ball> &rawBalls,
                                      QList<Ball> &trackedBalls) {
  int &counter = _ballLostFrameCounter[sensorId];

  if (!rawBalls.isEmpty()) {
    // If ball was previously lost from sensors but now it is back
    if (rawBalls.first().getPosition().isUnknown()) {
      rawBalls.first().setPositionKnown();
    }
    counter = BALL_LOST_FRAME_COUNTER_THRESHOLD;
    return;
  }
  if (!_ballLostFrameCounter.contains(sensorId)) {
    _ballLostFrameCounter.insert(sensorId, 0);
  }
  if (counter > 0) {
    counter--;
    trackedBalls.first().setConfidence(0.0f);
    trackedBalls.first().setPositionUnknown();
  } else {
    trackedBalls.clear();
  }
}
