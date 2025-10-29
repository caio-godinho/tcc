#ifndef LOSSFILTER_H
#define LOSSFILTER_H

#include "src/worldstate/ball.h"
#include "src/worldstate/eyeteam.h"
#include <QMap>
#include <QVector>
#include <qcontainerfwd.h>

class LossFilter {
public:
  LossFilter();
  ~LossFilter();

  // void filter(QMap<EyeTeam::Color, EyeTeam> rawTeams);
  void updateLossFilter(int sensorId, QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                        QMap<EyeTeam::Color, EyeTeam> &trackedTeams);
  // void updateRawTeams(QMap<EyeTeam::Color, EyeTeam> rawTeams);
  void initializeLostFrameCounter(int sensorId);
  void updateBallLossFilter(const int sensorId, QList<Ball> &rawBalls,
                            QList<Ball> &trackedBalls);

private:
  QMap<EyeTeam::Color, EyeTeam> _lossFilterTeams;
  // Vectors for each team storing the pair <robotID, counter>
  QHash<int, QMap<EyeTeam::Color, QVector<QPair<int, int>>>>
      _robotLostFrameCounter;
  QHash<int, int> _ballLostFrameCounter;
};

#endif
