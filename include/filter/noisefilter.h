#include "include/utils/wrtimer.h"
#include "include/worldstate/eyeteam.h"
#include <qcontainerfwd.h>

class NoiseFilter {
public:
  NoiseFilter();
  ~NoiseFilter();

  void filter(EyeTeam *team);

private:
  QVector<WRTimer> _playerInGameTimer;
};
