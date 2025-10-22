#include "src/filters/noisefilter.h"
#include "src/worldstate/eyeteam.h"
#include <iostream>
#include <qcontainerfwd.h>
#include <qhash.h>

#define FRAME_COUNTER_THRESHOLD 10

NoiseFilter::NoiseFilter() {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};

  for (EyeTeam::Color color : teamColors) {

    // Reserve a fixed memory space for better perfomance
    _robotInFrameCounter[color].reserve(MAX_NUM_IDS);

    for (int robotID = 0; robotID < MAX_NUM_IDS; robotID++) {
      _robotInFrameCounter[color].append({robotID, 0});
    }
  }
}

NoiseFilter::~NoiseFilter() {}

// void NoiseFilter::filter(QMap<EyeTeam::Color, EyeTeam> rawTeams) {}

void NoiseFilter::updateNoiseFilter(QMap<EyeTeam::Color, EyeTeam> &rawTeams) {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  for (EyeTeam::Color color : teamColors) {
    QHash<int, Robot> &rawRobots = rawTeams[color].getRobots();
    for (auto &it : _robotInFrameCounter[color]) {
      std::cout << "Robot ID: " << it.first << " Frame Counter: " << it.second
                << "\n";
      int &robotID = it.first;
      int &frameCounter = it.second;
      if (rawRobots.contains(robotID)) {
        if (frameCounter < FRAME_COUNTER_THRESHOLD) {
          (frameCounter)++;
          rawRobots.remove(robotID);
        }
      } else {
        frameCounter = 0;
      }
    }
  }
}
// void NoiseFilter::updateRawTeams(QMap<EyeTeam::Color, EyeTeam> rawTeams) {}
