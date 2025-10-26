#include "src/filters/lossfilter.h"
#include "src/filters/mergefilter.h"
#include "src/filters/noisefilter.h"
#include <GEARSystem/Types/angularspeed.hh>
#include <GEARSystem/Types/position.hh>
#include <GEARSystem/Types/velocity.hh>
#include <qdebug.h>
#include <qlist.h>
#include <qloggingcategory.h>
#include <qmap.h>
#include <qvector.h>
#include <src/entity/eyeclient/ssleyeclient.h>
#include <src/entity/eyeupdater/eyeupdater.h>
#include <src/worldstate/eyeteam.h>
#include <src/worldstate/worldstate.h>

#define MM2METER (1.0 / 1000.0)

Q_LOGGING_CATEGORY(EYEUPDATER, "[EYEUPDATER]");

EyeUpdater::EyeUpdater(SSLEyeClient *eyeClient) : _eyeClient(eyeClient) {
  _noiseFilter = NoiseFilter();
  _lossFilter = LossFilter();
  _mergeFilter = MergeFilter();
}

EyeUpdater::~EyeUpdater() {}

QString EyeUpdater::name() {
  QString name = QString("EyeUpdater");
  return name;
}

WorldState &EyeUpdater::getWorldState() {
  return _finalWorldState;
  // return _worldStateFrames.first();
}

const Ball &EyeUpdater::getRawBallObject() const {
  // return _worldStateFrames.first().getRawBalls().first();
  // return _worldStateFrames.begin()->getRawBalls().first();
  Ball *newBall = new Ball(0.0f, Position(false, 0.0, 0.0, 0.0),
                           Velocity(false, 0.0, 0.0), 0.0);
  return *newBall;
}

const Ball &EyeUpdater::getTrackedBallObject() const {
  // return _worldStateFrames.first().getTrackedBalls().first();
  Ball *newBall = new Ball(0.0f, Position(false, 0.0, 0.0, 0.0),
                           Velocity(false, 0.0, 0.0), 0.0);
  return *newBall;
}

bool EyeUpdater::isRawBallListEmpty() const {
  // return _worldStateFrames.first().getRawBalls().isEmpty();
  return true;
}

bool EyeUpdater::isTrackedBallListEmpty() const {
  // return _worldStateFrames.first().getTrackedBalls().isEmpty();
  return true;
}

// Helper function to update a team from a vision robot detection
void EyeUpdater::updateTeamFromVision(const SSL_DetectionRobot &visionRobot,
                                      EyeTeam &team) {
  int robotId = visionRobot.robot_id();
  Robot newRobot;
  newRobot.setRobotId(robotId);
  newRobot.setOrientation(Angle(true, visionRobot.orientation()));
  newRobot.setPosition(Position(true, MM2METER * visionRobot.x(),
                                MM2METER * visionRobot.y(), 0.0f));
  // TODO: set known velocity to false
  newRobot.setVelocity(Velocity(true, 0.0f, 0.0f));
  newRobot.setAngularSpeed(AngularSpeed(false, 0.0f));
  newRobot.setConfidence(visionRobot.confidence());
  newRobot.setHeight(MM2METER * visionRobot.height());

  // The [] operator creates a new element if it doesnt exists
  team.getRobots()[robotId] = newRobot;
  // team.getRobots().insert(robotId, newRobot);
}

// If vision has updates, update the raw data of world objects
void EyeUpdater::updateRawWorld(const SSL_DetectionFrame &frame,
                                QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                                QList<Ball> &rawBalls) {
  EyeTeam::Color blue = EyeTeam::Color::BLUE;
  EyeTeam::Color yellow = EyeTeam::Color::YELLOW;

  // Update blue team robots
  for (int i = 0; i < frame.robots_blue_size(); i++) {
    const SSL_DetectionRobot &visionRobot = frame.robots_blue(i);
    if (!visionRobot.has_confidence())
      continue;
    // updateTeamFromVision(visionRobot, rawTeams[EyeTeam::Color::BLUE]);
    // updateTeamFromVision(visionRobot,
    //                      (rawTeams.find(EyeTeam::Color::BLUE).value()));
    updateTeamFromVision(visionRobot, rawTeams[blue]);
  }

  // Update yellow team robots
  for (int i = 0; i < frame.robots_yellow_size(); i++) {
    const SSL_DetectionRobot &visionRobot = frame.robots_yellow(i);
    if (!visionRobot.has_confidence())
      continue;
    // updateTeamFromVision(visionRobot, rawTeams[EyeTeam::Color::YELLOW]);
    // updateTeamFromVision(visionRobot,
    // *_worldStateFrames.getRawRobotsTeamMutable(
    //                                       EyeTeam::Color::YELLOW));
    updateTeamFromVision(visionRobot, rawTeams[yellow]);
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
    // TODO: set known velocity to false
    newBall.setVelocity(Velocity(true, 0.0f, 0.0f));
    // _worldStateFrames.getRawBallsMutable()->append(newBall);
    rawBalls.append(newBall);
  }
}

void EyeUpdater::printWorldState(QMap<EyeTeam::Color, EyeTeam> teams,
                                 QVector<Ball> balls) {
  // qCInfo(EYEUPDATER) << "--- Raw World State ---";
  // Print Blue Team
  EyeTeam *blueTeam = &teams[EyeTeam::Color::BLUE];
  if (blueTeam) {
    qCInfo(EYEUPDATER) << "Blue Team Robots:" << blueTeam->getRobots().size();
    for (const auto &robot : blueTeam->getRobots()) {
      qCInfo(EYEUPDATER) << "  Robot ID:" << robot.getRobotId() << "| Pos: ("
                         << robot.getPosition().x() << ","
                         << robot.getPosition().y() << ")"
                         << "| Conf:" << robot.getConfidence()
                         << "| Vel:" << robot.getVelocity().abs();
    }
  }

  // Print Yellow Team
  EyeTeam *yellowTeam = &teams[EyeTeam::Color::YELLOW];
  if (yellowTeam) {
    qCInfo(EYEUPDATER) << "Yellow Team Robots:"
                       << yellowTeam->getRobots().size();
    for (const auto &robot : yellowTeam->getRobots()) {
      qCInfo(EYEUPDATER) << "  Robot ID:" << robot.getRobotId() << "| Pos: ("
                         << robot.getPosition().x() << ","
                         << robot.getPosition().y() << ")"
                         << "| Conf:" << robot.getConfidence()
                         << "| Vel:" << robot.getVelocity().abs();
    }
  }

  // Print Balls
  qCInfo(EYEUPDATER) << "Detected Balls:" << balls.size();
  for (const auto &ball : balls) {
    qCInfo(EYEUPDATER) << "  Ball Pos: (" << ball.getPosition().x() << ","
                       << ball.getPosition().y() << ")"
                       << "| Conf:" << ball.getConfidence()
                       << "| Vel:" << ball.getVelocity().abs();
  }
  qCInfo(EYEUPDATER) << "-----------------------";
}

void EyeUpdater::printTrackedWorldState() {
  WorldState &ws = getWorldState();

  qCInfo(EYEUPDATER) << "--- Tracked World State ---";

  // Print Blue Team
  EyeTeam *blueTeam = ws.getTrackedRobotsTeam(EyeTeam::Color::BLUE);
  if (blueTeam) {
    qCInfo(EYEUPDATER) << "Blue Team Robots:" << blueTeam->getRobots().size();
    for (const auto &robot : blueTeam->getRobots()) {
      qCInfo(EYEUPDATER) << "  Robot ID:" << robot.getRobotId() << "| Pos: ("
                         << robot.getPosition().x() << ","
                         << robot.getPosition().y() << ")"
                         << "| Conf:" << robot.getConfidence()
                         << "| Vel:" << robot.getVelocity().abs();
    }
  }

  // Print Yellow Team
  EyeTeam *yellowTeam = ws.getTrackedRobotsTeam(EyeTeam::Color::YELLOW);
  if (yellowTeam) {
    qCInfo(EYEUPDATER) << "Yellow Team Robots:"
                       << yellowTeam->getRobots().size();
    for (const auto &robot : yellowTeam->getRobots()) {
      qCInfo(EYEUPDATER) << "  Robot ID:" << robot.getRobotId() << "| Pos: ("
                         << robot.getPosition().x() << ","
                         << robot.getPosition().y() << ")"
                         << "| Conf:" << robot.getConfidence()
                         << "| Vel:" << robot.getVelocity().abs();
    }
  }

  // Print Balls
  const QList<Ball> &balls = ws.getTrackedBalls();
  qCInfo(EYEUPDATER) << "Detected Balls:" << balls.size();
  for (const auto &ball : balls) {
    qCInfo(EYEUPDATER) << "  Ball Pos: (" << ball.getPosition().x() << ","
                       << ball.getPosition().y() << ")"
                       << "| Conf:" << ball.getConfidence()
                       << "| Vel:" << ball.getVelocity().abs();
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

void updateTrackedRobots(QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                         QMap<EyeTeam::Color, EyeTeam> &trackedTeams) {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  for (EyeTeam::Color color : teamColors) {
    QHash<int, Robot> &rawRobots = rawTeams[color].getRobots();
    QHash<int, Robot> &trackedRobots = trackedTeams[color].getRobots();
    for (auto &robot : trackedRobots) {
      int robotId = robot.getRobotId();
      if (rawRobots.contains(robotId) && trackedRobots.contains(robotId))
        robot = rawRobots.value(robot.getRobotId());
    }
  }
}

void EyeUpdater::loop() {
  EyeTeam::Color blue = EyeTeam::Color::BLUE;
  EyeTeam::Color yellow = EyeTeam::Color::YELLOW;

  if (_eyeClient && _eyeClient->hasDetectionUpdate()) {
    _camerasCurrFrames = _eyeClient->getDetectionData();

    _previousWorldStateFrames = _worldStateFrames;
    _worldStateFrames.clear();

    for (const auto &frame : _camerasCurrFrames) {
      WorldState worldStateFrame = WorldState();
      // std::cout << "Frame: " << frame.camera_id() << "\n";
      QMap<EyeTeam::Color, EyeTeam> rawTeams;
      // rawTeams[blue] = *_finalWorldState.getRawRobotsTeam(blue);
      // rawTeams[yellow] = *_finalWorldState.getRawRobotsTeam(yellow);
      QMap<EyeTeam::Color, EyeTeam> trackedTeams;
      // trackedTeams[blue] = *_finalWorldState.getTrackedRobotsTeam(blue);
      // trackedTeams[yellow] = *_finalWorldState.getTrackedRobotsTeam(yellow);
      if (_previousWorldStateFrames.contains(frame.camera_id())) {
        trackedTeams[blue] =
            *_previousWorldStateFrames[frame.camera_id()].getTrackedRobotsTeam(
                blue);
        trackedTeams[yellow] =
            *_previousWorldStateFrames[frame.camera_id()].getTrackedRobotsTeam(
                yellow);
      } else {
        trackedTeams[blue] = EyeTeam();
        trackedTeams[yellow] = EyeTeam();
      }
      QList<Ball> rawBalls;

      updateRawWorld(frame, rawTeams, rawBalls);

      // if (rawTeams[yellow].getRobots().contains(3)) {
      //   std::cout << "Frame camera id: " << frame.camera_id() << "Confidence
      //   : "
      //             << rawTeams[yellow].getRobots()[3].getConfidence() << "\t";
      // }
      // std::cout << "Frame camera id: " << frame.camera_id() << "\n";

      _noiseFilter.updateNoiseFilter(frame.camera_id(), rawTeams, trackedTeams);
      _lossFilter.updateLossFilter(frame.camera_id(), rawTeams, trackedTeams);

      qCInfo(EYEUPDATER) << "--- Tracked World State ---";
      printWorldState(trackedTeams, rawBalls);

      updateTrackedRobots(rawTeams, trackedTeams);

      worldStateFrame.setRawRobotsTeam(blue, rawTeams[blue]);
      worldStateFrame.setRawRobotsTeam(yellow, rawTeams[yellow]);
      worldStateFrame.setTrackedRobotsTeam(blue, trackedTeams[blue]);
      worldStateFrame.setTrackedRobotsTeam(yellow, trackedTeams[yellow]);
      worldStateFrame.setRawBalls(rawBalls);

      // printRawWorldState(rawTeams, rawBalls);

      // _worldStateFrames.append(worldStateFrame);
      // _worldStateFrames.insert(frame.camera_id(), worldStateFrame);
      _worldStateFrames[frame.camera_id()] = worldStateFrame;
      // break;
    }
    // std::cout << "\n";

    _finalWorldState = _mergeFilter.updateMergeFilter(_worldStateFrames);

    // printRawWorldState();
    // printTrackedWorldState();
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
