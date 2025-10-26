#ifndef NOISEFILTER_H
#define NOISEFILTER_H

#include "src/worldstate/eyeteam.h"
#include <QMap>
#include <QVector>
#include <qcontainerfwd.h>

class NoiseFilter {
public:
  NoiseFilter();
  ~NoiseFilter();

  // void filter(QMap<EyeTeam::Color, EyeTeam> rawTeams);
  void updateNoiseFilter(int sensorId, QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                         QMap<EyeTeam::Color, EyeTeam> &trackedTeams);
  // void updateRawTeams(QMap<EyeTeam::Color, EyeTeam> rawTeams);
  void initializeInFrameCounter(int sensorId);

private:
  QMap<EyeTeam::Color, EyeTeam> _noiseFilterTeams;
  // For each source of frames (sensor), there are vectors for each team storing
  // the pair <robotID, counter>
  QHash<int, QMap<EyeTeam::Color, QHash<int, int>>> _robotInFrameCounter;
};

#endif
