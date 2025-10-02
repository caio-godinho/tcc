#include "include/entity/eyeupdater/eyeupdater.h"
#include "include/entity/eyeclient/ssleyeclient.h"
#include "include/worldstate/eyeteam.h"
#include "include/worldstate/worldstate.h"
#include <GEARSystem/Types/position.hh>
#include <GEARSystem/Types/velocity.hh>
#include <qdebug.h>
#include <qlist.h>
#include <qloggingcategory.h>

#define MM2METER (1.0 / 1000.0)

Q_LOGGING_CATEGORY(EYEUPDATER, "[EYEUPDATER]");

EyeUpdater::EyeUpdater(SSLEyeClient *eyeClient) : _eyeClient(eyeClient) {}

EyeUpdater::~EyeUpdater() {}

QString EyeUpdater::name() {
  QString name = QString("EyeUpdater");
  return name;
}

const WorldState &EyeUpdater::getWorldState() const { return _worldstate; }

const Ball &EyeUpdater::getRawBallObject() const {
  return _worldstate.getRawBalls().first();
}

const Ball &EyeUpdater::getTrackedBallObject() const {
  return _worldstate.getTrackedBalls().first();
}

bool EyeUpdater::isRawBallListEmpty() const {
  return _worldstate.getRawBalls().isEmpty();
}

bool EyeUpdater::isTrackedBallListEmpty() const {
  return _worldstate.getTrackedBalls().isEmpty();
}

// Helper function to update a team from a vision robot detection
void updateTeamFromVision(const SSL_DetectionRobot &visionRobot,
                          EyeTeam &team) {
  quint8 robotId = visionRobot.robot_id();

  // Check if robot exists, if not, create it
  if (team.getRobot(robotId) == nullptr) {
    Robot newRobot;
    newRobot.setRobotId(robotId);
    team.addRobot(newRobot);
  }

  team.setRobotOrientation(robotId, Angle(true, visionRobot.orientation()));
  team.setRobotPosition(robotId, Position(true, MM2METER * visionRobot.x(),
                                          MM2METER * visionRobot.y(), 0.0f));
  team.setRobotConfidence(robotId, visionRobot.confidence());
  team.setRobotHeight(robotId, MM2METER * visionRobot.height());
}

// If vision has updates, update the raw data of world objects
void EyeUpdater::updateRawWorld() {
  _camerasCurrFrames = _eyeClient->getDetectionData();

  // Clear previous raw ball data
  _worldstate.getRawBallsMutable()->clear();

  for (const auto &frame : _camerasCurrFrames) {
    // Update blue team robots
    for (int i = 0; i < frame.robots_blue_size(); i++) {
      const SSL_DetectionRobot &visionRobot = frame.robots_blue(i);
      if (!visionRobot.has_confidence())
        continue;
      updateTeamFromVision(visionRobot, *_worldstate.getRawRobotsTeamMutable(
                                            EyeTeam::Color::BLUE));
    }

    // Update yellow team robots
    for (int i = 0; i < frame.robots_yellow_size(); i++) {
      const SSL_DetectionRobot &visionRobot = frame.robots_yellow(i);
      if (!visionRobot.has_confidence())
        continue;
      updateTeamFromVision(visionRobot, *_worldstate.getRawRobotsTeamMutable(
                                            EyeTeam::Color::YELLOW));
    }

    // Update balls
    for (int i = 0; i < frame.balls_size(); i++) {
      const SSL_DetectionBall &visionBall = frame.balls(i);
      if (!visionBall.has_confidence())
        continue;

      Ball newBall;
      newBall.setConfidence(visionBall.confidence());
      newBall.setArea(visionBall.area());
      newBall.setPosition(Position(true, MM2METER * visionBall.x(),
                                   MM2METER * visionBall.y(),
                                   MM2METER * visionBall.z()));
      _worldstate.getRawBallsMutable()->append(newBall);
    }
  }
}

void EyeUpdater::printWorldState() {
  const WorldState &ws = getWorldState();

  qCInfo(EYEUPDATER) << "--- Raw World State ---";

  // Print Blue Team
  const EyeTeam *blueTeam = ws.getRawRobotsTeam(EyeTeam::Color::BLUE);
  if (blueTeam) {
    qCInfo(EYEUPDATER) << "Blue Team Robots:" << blueTeam->getRobots().size();
    for (const auto &robot : blueTeam->getRobots()) {
      qCInfo(EYEUPDATER) << "  Robot ID:" << robot.getRobotId() << "| Pos: ("
                         << robot.getPosition().x() << ","
                         << robot.getPosition().y() << ")"
                         << "| Conf:" << robot.getConfidence();
    }
  }

  // Print Yellow Team
  const EyeTeam *yellowTeam = ws.getRawRobotsTeam(EyeTeam::Color::YELLOW);
  if (yellowTeam) {
    qCInfo(EYEUPDATER) << "Yellow Team Robots:"
                       << yellowTeam->getRobots().size();
    for (const auto &robot : yellowTeam->getRobots()) {
      qCInfo(EYEUPDATER) << "  Robot ID:" << robot.getRobotId() << "| Pos: ("
                         << robot.getPosition().x() << ","
                         << robot.getPosition().y() << ")"
                         << "| Conf:" << robot.getConfidence();
    }
  }

  // Print Balls
  const QList<Ball> &balls = ws.getRawBalls();
  qCInfo(EYEUPDATER) << "Detected Balls:" << balls.size();
  for (const auto &ball : balls) {
    qCInfo(EYEUPDATER) << "  Ball Pos: (" << ball.getPosition().x() << ","
                       << ball.getPosition().y() << ")"
                       << "| Conf:" << ball.getConfidence();
  }
  qCInfo(EYEUPDATER) << "-----------------------";
}

bool EyeUpdater::hasDetectionUpdates(int timeout) const {
  return _newDetectionUpdates.tryAcquire(1, timeout);
}

bool EyeUpdater::hasGeometryUpdates() const {
  return _newGeometryUpdates.tryAcquire();
}

SSL_GeometryFieldSize EyeUpdater::getFieldGeometry() const {
  return _eyeClient->getGeometryData().field();
}

void EyeUpdater::loop() {
  if (_eyeClient && _eyeClient->hasDetectionUpdate()) {
    updateRawWorld();
    // printWorldState();
    // Detection Release update
    if (_newDetectionUpdates.available() == 0)
      _newDetectionUpdates.release();
  }

  if (_eyeClient && _eyeClient->hasGeometryUpdate()) {
    // Geometry Release update
    if (_newGeometryUpdates.available() == 0)
      _newGeometryUpdates.release();
  }
}

void EyeUpdater::initialization() {}
void EyeUpdater::finalization() {}
