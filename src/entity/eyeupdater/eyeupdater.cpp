#include "src/utils/color.hh"
#include <GEARSystem/Types/position.hh>
#include <qlist.h>
#include <src/entity/eyeclient/ssleyeclient.h>
#include <src/entity/eyeupdater/eyeupdater.h>

#define MM2METER (1 / 1000.0)

EyeUpdater::EyeUpdater(const SSLEyeClient *eyeClient) : _eyeClient(eyeClient) {
  _worldstate = WorldState();
}

EyeUpdater::~EyeUpdater() {}

void addRobotToTeam(const SSL_DetectionRobot &visionRobot, Team team) {
  quint8 robotId = visionRobot.robot_id();
  Angle ori = Angle(true, visionRobot.orientation());
  Position pos = Position(true, MM2METER * visionRobot.x(),
                          MM2METER * visionRobot.y(), 0.0f);

  team.addPlayer(robotId);
  team.setOrientation(robotId, ori);
  team.setPosition(robotId, pos);
  // robot.setConfidence(visionRobot.confidence());
  // robot.setHeight(MM2METER * visionRobot.height());
}

// If vision has updates, update the raw data of world objects
void EyeUpdater::updateRawWorld(SSLEyeClient &visionClient) {
  if (visionClient.hasDetectionUpdate() == false) {
    return;
  }

  QList<SSL_DetectionRobot> rawRobotsBlue;
  QList<SSL_DetectionRobot> rawRobotsYellow;
  SSL_DetectionRobot visionRobot;
  _camerasCurrFrames = visionClient.getDetectionData();

  for (auto it : _camerasCurrFrames) {
    // Add blue team robots
    for (int i = 0; i < it.robots_blue_size(); i++) {
      visionRobot = it.robots_blue().Get(i);
      // If robot has no confidence, it was not detected
      if (visionRobot.has_confidence() == false) {
        continue;
      }
      rawRobotsBlue.append(visionRobot);
    }

    // Add yellow team robots
    for (int i = 0; i < it.robots_yellow_size(); i++) {
      visionRobot = it.robots_yellow().Get(i);
      // If robot has no confidence, it was not detected
      if (visionRobot.has_confidence() == false) {
        continue;
      }
      rawRobotsYellow.append(visionRobot);
    }

    _worldstate.setRawRobotsList(Color::BLUE, rawRobotsBlue);
    _worldstate.setRawRobotsList(Color::YELLOW, rawRobotsYellow);
  }
}

void EyeUpdater::loop() {}

void EyeUpdater::initialization() {}
void EyeUpdater::finalization() {}
