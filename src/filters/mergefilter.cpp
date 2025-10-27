#include "src/filters/mergefilter.h"
#include "src/worldstate/eyeteam.h"
#include "src/worldstate/worldstate.h"
#include <iostream>
#include <qcontainerfwd.h>
#include <qhash.h>
#include <qmap.h>

MergeFilter::MergeFilter() {}
MergeFilter::~MergeFilter() {}

WorldState
MergeFilter::updateMergeFilter(QHash<int, WorldState> worldStateFrames) {
  WorldState finalWorldState = WorldState();
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  QMap<EyeTeam::Color, QHash<int, Robot>> auxRobotTeams;
  Ball trackedBall;
  float ballMaxConfidence = 0.0f;

  _robotsMaxConfidences.clear();

  for (auto worldState : worldStateFrames) {
    for (EyeTeam::Color color : teamColors) {
      QHash<int, Robot> frameRobotTeam =
          (*worldState.getTrackedRobotsTeam(color)).getRobots();
      for (auto robot : frameRobotTeam) {
        QHash<int, float> &confidencesHash = _robotsMaxConfidences[color];
        if (!confidencesHash.contains(robot.getRobotId())) {
          confidencesHash[robot.getRobotId()] = robot.getConfidence();
          auxRobotTeams[color][robot.getRobotId()] = robot;
          continue;
        }
        if (robot.getConfidence() > confidencesHash[robot.getRobotId()]) {
          confidencesHash[robot.getRobotId()] = robot.getConfidence();
          auxRobotTeams[color][robot.getRobotId()] = robot;
        }
      }
    }
    if (!worldState.getTrackedBalls().isEmpty()) {
      const Ball frameBall = worldState.getTrackedBalls().first();
      if (frameBall.getConfidence() > ballMaxConfidence) {
        trackedBall = frameBall;
        ballMaxConfidence = frameBall.getConfidence();
      }
    }
  }

  EyeTeam finalYellowTeam = EyeTeam(EyeTeam::Color::YELLOW);
  finalYellowTeam.getRobots() = auxRobotTeams[EyeTeam::Color::YELLOW];

  EyeTeam finalBlueTeam = EyeTeam(EyeTeam::Color::BLUE);
  finalBlueTeam.getRobots() = auxRobotTeams[EyeTeam::Color::BLUE];

  finalWorldState.setTrackedRobotsTeam(EyeTeam::Color::YELLOW, finalYellowTeam);
  finalWorldState.setTrackedRobotsTeam(EyeTeam::Color::BLUE, finalBlueTeam);

  QList<Ball> trackedBallsList;
  trackedBallsList.append(trackedBall);
  finalWorldState.setTrackedBalls(trackedBallsList);

  return finalWorldState;
}
