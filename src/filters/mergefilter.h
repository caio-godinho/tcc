#ifndef MERGEFILTER_H
#define MERGEFILTER_H

#include "src/worldstate/eyeteam.h"
#include "src/worldstate/worldstate.h"
#include <QMap>
#include <QVector>
#include <qcontainerfwd.h>

class MergeFilter {
public:
  MergeFilter();
  ~MergeFilter();

  // Merge all available worldStates into a single one
  WorldState updateMergeFilter(QHash<int, WorldState> worldStateFrames);

private:
  QMap<EyeTeam::Color, EyeTeam> _mergeFilterTeams;
  // Vectors for each team storing the pair <robotID, maximumConfidence>
  QMap<EyeTeam::Color, QHash<int, float>> _robotsMaxConfidences;
};

#endif
