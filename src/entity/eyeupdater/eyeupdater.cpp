#include "src/filters/kalmanfilters/robotskalmanfilter.h"
#include "src/filters/lossfilter.h"
#include "src/filters/mergefilter.h"
#include "src/filters/noisefilter.h"
#include <GEARSystem/Types/angularspeed.hh>
#include <GEARSystem/Types/position.hh>
#include <GEARSystem/Types/velocity.hh>
#include <GEARSystem/sensor.hh>
#include <qdebug.h>
#include <qhash.h>
#include <qlist.h>
#include <qlogging.h>
#include <qloggingcategory.h>
#include <qmap.h>
#include <qvector.h>
#include <src/entity/eyeclient/ssleyeclient.h>
#include <src/entity/eyeupdater/eyeupdater.h>
#include <src/worldstate/eyeteam.h>
#include <src/worldstate/worldstate.h>
#include <string>

#define MM2METER (1.0 / 1000.0)

Q_LOGGING_CATEGORY(EYEUPDATER, "[EYEUPDATER]");

EyeUpdater::EyeUpdater(SSLEyeClient *eyeClient) : _eyeClient(eyeClient) {
  _noiseFilter = NoiseFilter();
  _lossFilter = LossFilter();
  _mergeFilter = MergeFilter();
  _robotsKalmanFilter = RobotsKalmanFilter();
  _logTimer.start();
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
  return _finalWorldState.getRawBalls().first();
}

const Ball &EyeUpdater::getTrackedBallObject() const {
  return _finalWorldState.getTrackedBalls().first();
}

bool EyeUpdater::isRawBallListEmpty() const {
  return _finalWorldState.getRawBalls().isEmpty();
}

bool EyeUpdater::isTrackedBallListEmpty() const {
  return _finalWorldState.getTrackedBalls().isEmpty();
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
    updateTeamFromVision(visionRobot, rawTeams[blue]);
  }

  // Update yellow team robots
  for (int i = 0; i < frame.robots_yellow_size(); i++) {
    const SSL_DetectionRobot &visionRobot = frame.robots_yellow(i);
    if (!visionRobot.has_confidence())
      continue;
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
      QMap<EyeTeam::Color, EyeTeam> rawTeams;
      QMap<EyeTeam::Color, EyeTeam> trackedTeams;
      QList<Ball> rawBalls;
      QList<Ball> trackedBalls;

      if (_previousWorldStateFrames.contains(frame.camera_id())) {
        trackedTeams[blue] =
            *_previousWorldStateFrames[frame.camera_id()].getTrackedRobotsTeam(
                blue);
        trackedTeams[yellow] =
            *_previousWorldStateFrames[frame.camera_id()].getTrackedRobotsTeam(
                yellow);
        // Para descomentar, precisa implementar loss filter para bolas
        trackedBalls =
            _previousWorldStateFrames[frame.camera_id()].getTrackedBalls();
      } else {
        trackedTeams[blue] = EyeTeam();
        trackedTeams[yellow] = EyeTeam();
        trackedBalls = QList<Ball>();
      }

      updateRawWorld(frame, rawTeams, rawBalls);

      /* ROBOTS FILTERING */
      _noiseFilter.updateNoiseFilter(frame.camera_id(), rawTeams, trackedTeams);
      _lossFilter.updateLossFilter(frame.camera_id(), rawTeams, trackedTeams);

      // updateTrackedRobots(rawTeams, trackedTeams);
      _robotsKalmanFilter.updateRobotsKalmanFilter(frame.camera_id(), rawTeams,
                                                   trackedTeams);

      /* BALLS FILTERING */
      _noiseFilter.updateBallNoiseFilter(frame.camera_id(), rawBalls,
                                         trackedBalls);
      _lossFilter.updateBallLossFilter(frame.camera_id(), rawBalls,
                                       trackedBalls);

      worldStateFrame.setRawRobotsTeam(blue, rawTeams[blue]);
      worldStateFrame.setRawRobotsTeam(yellow, rawTeams[yellow]);
      worldStateFrame.setTrackedRobotsTeam(blue, trackedTeams[blue]);
      worldStateFrame.setTrackedRobotsTeam(yellow, trackedTeams[yellow]);
      worldStateFrame.setRawBalls(rawBalls);
      worldStateFrame.setTrackedBalls(trackedBalls);

      // printRawWorldState(rawTeams, rawBalls);

      _worldStateFrames[frame.camera_id()] = worldStateFrame;
    }

    _finalWorldState = _mergeFilter.updateMergeFilter(_worldStateFrames);

    // Log data
    _logTimer.stop();
    logRobots(*_finalWorldState.getRawRobotsTeamsMutable(),
              *_finalWorldState.getTrackedRobotsTeamsMutable(), "kalman",
              _logTimer.timesec());

    updateToSensor(*_finalWorldState.getTrackedRobotsTeamsMutable(),
                   getTrackedBallObject());

    // printRawWorldState();
    // printTrackedWorldState();

    // Detection Release update
    if (_newDetectionUpdates.available() == 0)
      _newDetectionUpdates.release();
  }

  if (_eyeClient && _eyeClient->hasGeometryUpdate()) {
    // Request data to EyeClient
    SSL_GeometryData geometryData = _eyeClient->getGeometryData();

    // Process
    processGeometryData(geometryData);

    // Geometry Release update
    if (_newGeometryUpdates.available() == 0)
      _newGeometryUpdates.release();
  }
}

void EyeUpdater::updateToSensor(QMap<EyeTeam::Color, EyeTeam> teams,
                                Ball ball) {
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};
  QHash<int, Robot> robots;
  int teamId;
  for (EyeTeam::Color color : teamColors) {
    teamId = (color == EyeTeam::Color::YELLOW) ? YELLOW_TEAM_ID : BLUE_TEAM_ID;
    robots = teams[color].getRobots();
    for (Robot robot : robots) {
      _sensor.setPlayerPosition(teamId, robot.getRobotId(),
                                robot.getPosition());
      _sensor.setPlayerVelocity(teamId, robot.getRobotId(),
                                robot.getVelocity());
      _sensor.setPlayerOrientation(teamId, robot.getRobotId(),
                                   robot.getOrientation());
    }
  }

  _sensor.setBallPosition(0, ball.getPosition());
  _sensor.setBallVelocity(0, ball.getVelocity());
  // std::cout << name().toStdString() << ", set at ("
  //           << ((_position.x() > 0) ? " " : "") << _position.x() << ", "
  //           << ((_position.y() > 0) ? " " : "") << _position.y()
  //           << "), velocity=" << _velocity.abs()
  //           << ", angle=" <<
  //           GEARSystem::Angle::toDegrees(_orientation.value())
  //           << ".\n";
}

void EyeUpdater::processGeometryData(const SSL_GeometryData &geometryData) {
  // Get field data
  const SSL_GeometryFieldSize &field = geometryData.field();

  // Calc centerRadius and areaRadius
  float centerRadius = 0.0;
  float areaRadius = 0.0;
  for (int i = 0; i < field.field_arcs_size(); i++) {
    const SSL_FieldCircularArc arc = field.field_arcs(i);
    if (arc.name() == "CenterCircle") // SSL/VSS
      centerRadius = arc.radius() + arc.thickness() / 2;
    if (arc.name() == "LeftFieldLeftPenaltyArc") // SSL only
      areaRadius = arc.radius() + arc.thickness() / 2;
  }

  // Calc areaWidth and areaStretch
  float areaWidth = 0.0;
  float areaStretch = 0.0;
  for (int i = 0; i < field.field_lines_size(); i++) {
    const SSL_FieldLineSegment line = field.field_lines(i);

    // Defense width
    if (line.name() == "RightPenaltyStretch") { // SSL/VSS
      areaWidth =
          field.field_length() / 2 - line.p1().x() - line.thickness() / 2;
      areaStretch = 2 * fabs(line.p1().y());
      break;
    }
  }

  // Calc goalDepth and areaLength
  float goalDepth = field.goal_depth();
  float areaLength = areaStretch + 2 * areaRadius; // SSL/VSS

  // Update to system
  _sensor.setFieldCenter(Position(true, 0.0, 0.0, 0.0));
  _sensor.setFieldTopRightCorner(
      Position(true, (field.field_length() / 2.0) * MM2METER,
               (field.field_width() / 2.0) * MM2METER, 0.0));
  _sensor.setFieldTopLeftCorner(
      Position(true, (-field.field_length() / 2.0) * MM2METER,
               (field.field_width() / 2.0) * MM2METER, 0.0));
  _sensor.setFieldBottomLeftCorner(
      Position(true, (-field.field_length() / 2.0) * MM2METER,
               (-field.field_width() / 2.0) * MM2METER, 0.0));
  _sensor.setFieldBottomRightCorner(
      Position(true, (field.field_length() / 2.0) * MM2METER,
               (-field.field_width() / 2.0) * MM2METER, 0.0));
  _sensor.setRightPenaltyMark(Position(
      true, (field.field_length() / 2.0 - areaRadius) * MM2METER, 0.0, 0.0));
  _sensor.setLeftPenaltyMark(Position(
      true, (-field.field_length() / 2.0 + areaRadius) * MM2METER, 0.0, 0.0));
  _sensor.setLeftGoalPosts(
      Position(true, (-field.field_length() / 2.0) * MM2METER,
               (-field.goal_width() / 2.0) * MM2METER, 0.0),
      Position(true, (-field.field_length() / 2.0) * MM2METER,
               (field.goal_width() / 2.0) * MM2METER, 0.0));
  _sensor.setRightGoalPosts(
      Position(true, (field.field_length() / 2.0) * MM2METER,
               (field.goal_width() / 2.0) * MM2METER, 0.0),
      Position(true, (field.field_length() / 2.0) * MM2METER,
               (-field.goal_width() / 2.0) * MM2METER, 0.0));
  _sensor.setFieldCenterRadius(centerRadius * MM2METER);
  _sensor.setGoalArea(areaLength * MM2METER, areaWidth * MM2METER,
                      areaRadius * MM2METER);
  _sensor.setGoalDepth(goalDepth * MM2METER);

  // if (_debugGeometry) {
  //   printf("[Geometry Data]\n");
  //   printf("Field Dimensions:\n");
  //   printf("  -field_length=%d (mm)\n", field.field_length());
  //   printf("  -field_width=%d (mm)\n", field.field_width());
  //   printf("  -boundary_width=%d (mm)\n", field.boundary_width());
  //   printf("  -goal_width=%d (mm)\n", field.goal_width());
  //   printf("  -goal_depth=%d (mm)\n", field.goal_depth());
  //   }
}

void EyeUpdater::initialization() {
  // WRBackbone connect (as Sensor)
  _sensor.connect("127.0.0.1", 0);
  if (_sensor.isConnected())
    qInfo(EYEUPDATER) << "Connected to WRBackbone.";
  else {
    qInfo(EYEUPDATER) << "[ERROR] Cannot connect to WRBackbone.";
    this->stopRunning();
    return;
  }

  // Sensor configuration
  _sensor.addBall(0);
  _sensor.addTeam(static_cast<int>(YELLOW_TEAM_ID), "Warthog Robotics");
  _sensor.addTeam(static_cast<int>(BLUE_TEAM_ID), "Opponent");
  qInfo(EYEUPDATER) << "Teams #" << static_cast<int>(YELLOW_TEAM_ID)
                    << " (yellow) and #" << static_cast<int>(BLUE_TEAM_ID)
                    << " (blue) created.";
  for (int i = 0; i < MAX_NUM_IDS; i++) {
    _sensor.addPlayer(YELLOW_TEAM_ID, i);
    _sensor.addPlayer(BLUE_TEAM_ID, i);
    qInfo(EYEUPDATER) << "Player #" << i << " created.";
  }
}

void EyeUpdater::finalization() { _sensor.disconnect(); }

void EyeUpdater::logRobots(QMap<EyeTeam::Color, EyeTeam> rawTeams,
                           QMap<EyeTeam::Color, EyeTeam> trackedTeams,
                           std::string dirName, double timeStamp) {
  static double data[100];
  const auto teamColors = {EyeTeam::Color::YELLOW, EyeTeam::Color::BLUE};

  for (EyeTeam::Color color : teamColors) {
    const QHash<int, Robot> &rawRobots = rawTeams[color].getRobots();
    const QHash<int, Robot> &trackedRobots = trackedTeams[color].getRobots();
    for (const Robot &trackedRobot : trackedRobots) {
      data[0] = timeStamp;
      if (rawRobots.contains(trackedRobot.getRobotId())) {
        const Robot &rawRobot = rawRobots[trackedRobot.getRobotId()];
        data[1] = rawRobot.getPosition().x();
        data[2] = rawRobot.getPosition().y();
        data[3] = rawRobot.getOrientation().value();
      } else {
        data[1] = -100000;
        data[2] = -100000;
        data[3] = -100000;
      }
      data[4] = trackedRobot.getPosition().x();
      data[5] = trackedRobot.getPosition().y();
      data[6] = trackedRobot.getOrientation().value();
      data[7] = trackedRobot.getVelocity().x();
      data[8] = trackedRobot.getVelocity().y();
      std::string fileName = colorToString(color) + "_" + "robot" + "_" +
                             std::to_string(trackedRobot.getRobotId());
      _log.write(fileName,
                 "[Time],[RawX],[RawY],[RawAngle],[FilterX],[FilterY],"
                 "[FilterAngle],[VelocityX],[VelocityY]",
                 data, 9, (dirName + "/"));
    }
  }
}

std::string EyeUpdater::colorToString(EyeTeam::Color color) {
  return (color == EyeTeam::Color::YELLOW) ? ("yellow") : ("blue");
}
