//========================================================================
//  This software is free: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License Version 3,
//  as published by the Free Software Foundation.
//
//  This software is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  Version 3 in the file COPYING that came with this distribution.
//  If not, see <http://www.gnu.org/licenses/>.
//========================================================================
/*!
\file    soccerview.h
\brief   C++ Interface: GLSoccerView
\author  Joydeep Biswas (C) 2011
*/
//========================================================================

#ifndef SOCCERVIEW_H
#define SOCCERVIEW_H

#include "3rdparty/proto/messages_robocup_ssl_geometry.pb.h"
#include "gltext.h"
#include "util/field.h"
#include "util/geometry.h"
#include <GL/glu.h>
#include <QMouseEvent>
#include <QMutex>
#include <QVector>
#include <QWidget>
#include <QtOpenGL>
#include <QtOpenGLWidgets>
#include <cstdio>
#include <float.h>
#include <math.h>

#include "src/entity/eyebase.h"
#include "src/utils/fieldtype.h"
#include "src/utils/wrtimer.h"
#include "src/worldstate/ball.h"
#include "src/worldstate/eyeteam.h"
#include "src/worldstate/robot.h"

using namespace std;

#define FIELD_COLOR 0.0, 0.5686, 0.0980, 1.0
#define FIELD_LINES_COLOR 1.0, 1.0, 1.0, 1.0

#define METER2MM (1000.0)
#define PATHDRAWING_FRAMES 20
#define PATHDRAWING_FREQUENCY_HZ 20

class GLSoccerView : public QOpenGLWidget {
  Q_OBJECT

public:
  struct FieldDimensions {
    vector<FieldLine *> lines;
    vector<FieldCircularArc *> arcs;
    vector<FieldTriangle *> triangles;
    double field_length;
    double field_width;
    double boundary_width;
    FieldDimensions();
  };

  struct SoccerViewRobot {
    bool hasAngle;
    vector2d loc;
    double angle;
    int id;
    double conf;
    int team;
    int cameraID;
  };

  typedef enum { teamUnknown = 0, teamBlue, teamYellow } TeamTypes;

private:
  static constexpr double minZValue = -10;
  static constexpr double maxZValue = 10;
  static constexpr double FieldZ = 1.0;
  static constexpr double RobotZ = 2.0;
  static constexpr double BallZ = 3.0;
  static const int PreferedWidth = 1024;
  static const int PreferedHeight = 768;
  static constexpr double MinRedrawInterval =
      0.016; /// Minimum time between graphics updates (limits the fps)
  static const int unknownRobotID = -1;

  WRTimer _pathDrawingTimer;
  QVector<QVector<SoccerViewRobot>> robots;
  QVector<vector2d> robotsVelocities;
  QVector<vector2d> balls;
  vector2d ballsVelocityVec;
  QMutex graphicsMutex;
  GLText glText;

  GLuint blueRobotShape;
  GLuint yellowRobotShape;
  GLuint greyRobotShape;
  GLuint blueCircleRobotShape;
  GLuint yellowCircleRobotShape;
  GLuint greyCircleRobotShape;

  double viewScale; /// Ratio of world space to screen space coordinates
  double viewXOffset;
  double viewYOffset;

  bool leftButton;
  bool midButton;
  bool rightButton;
  int mouseStartX;
  int mouseStartY;

  double tLastRedraw;

  double ballVelocity;

  FieldDimensions fieldDim;

  FieldTypes::FieldType _fieldType;

private:
  void drawFieldLines(FieldDimensions &dimensions);
  void drawRobots();
  void drawRobotsVelocities();
  void drawBalls();
  void drawBallsVelocities();
  void drawQuad(vector2d loc1, vector2d loc2, double z = 0.0);
  void drawQuad(double x1, double y1, double x2, double y2, double z = 0.0) {
    drawQuad(vector2d(x1, y1), vector2d(x2, y2), z);
  }
  void drawQuad(vector2d v1, vector2d v2, vector2d v3, vector2d v4, double z);
  void drawArc(vector2d loc, double r1, double r2, double theta1, double theta2,
               double z = 0.0, double dTheta = -1);
  void drawArc(double x, double y, double r1, double r2, double theta1,
               double theta2, double z = 0.0, double dTheta = -1) {
    drawArc(vector2d(x, y), r1, r2, theta1, theta2, z, dTheta);
  }
  void drawTriangle(vector2d v1, vector2d v2, vector2d v3, double z);
  void recomputeProjection();
  void drawRobot(vector2d loc, double theta, double conf, int robotID, int team,
                 bool hasAngle);
  void drawRobot(int team, bool hasAngle, bool useDisplayLists);
  void drawRobotPath(vector2d loc, int team);
  void drawBall(vector2d loc);
  void drawBallPath(vector2d loc);
  void drawVector(vector2d v1, vector2d v2, double z);
  void vectorTextTest();
  void writeBallVelocity();

  void updateFieldDimensions();
  void cleanupFieldLines();

protected:
  void paintEvent(QPaintEvent *event);
  void wheelEvent(QWheelEvent *event);
  void mouseMoveEvent(QMouseEvent *event);
  void mousePressEvent(QMouseEvent *event);
  void mouseReleaseEvent(QMouseEvent *event);
  void keyPressEvent(QKeyEvent *event);
  void resizeEvent(QResizeEvent *event);
  void initializeGL();
  void resizeGL(int width, int height);
  QSize sizeHint() const { return QSize(PreferedWidth, PreferedHeight); }

public:
  GLSoccerView(FieldTypes::FieldType fieldType, QWidget *parent = 0);
  ~GLSoccerView();
  void updateDetection(QMap<EyeTeam::Color, const EyeTeam *> &objRobots,
                       const Ball *objBall);
  void updateFieldGeometry(const SSL_GeometryFieldSize &fieldSize);
  void clearDetectionView();
  void clearGeometryView();
  void setFieldType(FieldTypes::FieldType fieldType);

public slots:
  void resetView();
private slots:
  void redraw();
signals:
  void postRedraw();
};

#endif
