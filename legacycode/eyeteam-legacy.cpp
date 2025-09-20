#include <qcontainerfwd.h>
#include <qdebug.h>
#include <src/worldstate/eyeteam.h>

EyeTeam::EyeTeam(Color teamColor, QString teamName)
    : Team(static_cast<int>(teamColor), teamName) {
  _playersConfidences.clear();
  _playersHeights.clear();
  _availablePlayers = QVector<bool>();
}

EyeTeam::~EyeTeam() {
  QHashIterator<uint8, float *> it(_playersConfidences);
  while (it.hasNext()) {
    // When created, the iterator points to an invalid position conceptually
    // before the first element of the hash
    delEyePlayer(it.next().key());
  }
}

const QVector<bool> EyeTeam::availablePlayers() { return _availablePlayers; }

// Returns the ssl-vision detection confidence of the player in the interval
// [0-1]
const float *EyeTeam::confidence(uint8 playerNum) const {
  // Returns the player confidence
  return _playersConfidences[playerNum];
}

// Returns the height of the player in [m]
const float *EyeTeam::height(uint8 playerNum) const {
  // Returns the player height
  return _playersHeights[playerNum];
}

void EyeTeam::setConfidence(uint8 playerNum, const float &conf) {
  // Sets the player confidence
  if (isValid()) {
    *_playersConfidences[playerNum] = conf;
  }
}

void EyeTeam::setHeight(uint8 playerNum, const float &h) {
  // Sets the player height
  if (isValid()) {
    *_playersHeights[playerNum] = h;
  }
}

void EyeTeam::addEyePlayer(uint8 playerNum) {
  // Adds the player
  addPlayer(playerNum);
  (void)_playersConfidences.insert(playerNum, new float);
  (void)_playersHeights.insert(playerNum, new float);
  (void)_availablePlayers.insert(playerNum, playerNum);
}

void EyeTeam::delEyePlayer(uint8 playerNum) {
  // Deletes the player
  delPlayer(playerNum);
  (void)delete (_playersConfidences[playerNum]);
  (void)delete (_playersHeights[playerNum]);
  (void)_playersConfidences.remove(playerNum);
  (void)_playersHeights.remove(playerNum);
  (void)_availablePlayers.remove(playerNum);
}
