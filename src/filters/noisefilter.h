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
  void updateNoiseFilter(QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                         QMap<EyeTeam::Color, EyeTeam> &trackedTeams);
  // void updateRawTeams(QMap<EyeTeam::Color, EyeTeam> rawTeams);

private:
  QMap<EyeTeam::Color, EyeTeam> _noiseFilterTeams;
  // Vectors for each team storing the pair <robotID, counter>
  QMap<EyeTeam::Color, QVector<QPair<int, int>>> _robotInFrameCounter;
};

#endif
