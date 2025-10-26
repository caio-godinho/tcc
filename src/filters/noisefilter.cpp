#include "src/filters/noisefilter.h"
#include "src/worldstate/eyeteam.h"
#include <iostream>
#include <qcontainerfwd.h>
#include <qhash.h>

#define FRAME_COUNTER_THRESHOLD 50

NoiseFilter::NoiseFilter() {}

NoiseFilter::~NoiseFilter() {}

// void NoiseFilter::filter(QMap<EyeTeam::Color, EyeTeam> rawTeams) {}

void NoiseFilter::initializeInFrameCounter(int sensorId) {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};

  for (EyeTeam::Color color : teamColors) {

    // Reserve a fixed memory space for better perfomance
    _robotInFrameCounter[sensorId][color].reserve(MAX_NUM_IDS);

    for (int robotID = 0; robotID < MAX_NUM_IDS; robotID++) {
      _robotInFrameCounter[sensorId][color].insert(robotID, 0);
    }
  }
}

void NoiseFilter::updateNoiseFilter(
    int sensorId, QMap<EyeTeam::Color, EyeTeam> &rawTeams,
    QMap<EyeTeam::Color, EyeTeam> &trackedTeams) {
  if (!_robotInFrameCounter.contains(sensorId)) {
    initializeInFrameCounter(sensorId);
  }
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  for (EyeTeam::Color color : teamColors) {
    QHash<int, Robot> &rawRobots = rawTeams[color].getRobots();
    QHash<int, Robot> &trackedRobots = trackedTeams[color].getRobots();
    for (int robotID = 0; robotID < MAX_NUM_IDS; robotID++) {
      // std::cout << "Robot ID: " << it.first << " Frame Counter: " <<
      // it.second
      //           << "\n";
      int &frameCounter = _robotInFrameCounter[sensorId][color][robotID];
      if (rawRobots.contains(robotID)) {
        if (frameCounter < FRAME_COUNTER_THRESHOLD) {
          (frameCounter)++;
          rawRobots.remove(robotID);
        } else {
          if (!trackedRobots.contains(robotID)) {
            // std::cout << "IN\n";
            trackedTeams[color].addRobot(rawRobots[robotID]);
          }
        }
      } else {
        frameCounter = 0;
      }
    }
  }
}
// void NoiseFilter::updateRawTeams(QMap<EyeTeam::Color, EyeTeam> rawTeams) {}
