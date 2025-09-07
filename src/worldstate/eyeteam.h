#ifndef EYETEAM_H
#define EYETEAM_H

#include <GEARSystem/Types/team.hh>

// Class that represents a ssl team. All measurable robot atributes are in SI
// units: meters, seconds and radians.
class EyeTeam : public Team {
public:
  enum class Color { YELLOW, BLUE };

  EyeTeam(Color teamColor, QString teamName);
  ~EyeTeam();
  const float *confidence(uint8 playerNum) const;
  const float *height(uint8 playerNum) const;

  void setConfidence(uint8 playerNum, const float &conf);
  void setHeight(uint8 playerNum, const float &h);

  void addEyePlayer(uint8 playerNum);
  void delEyePlayer(uint8 playerNum);

private:
  Color color;
  QHash<uint8, float *> _playersConfidences;
  QHash<uint8, float *> _playersHeights;
};

#endif // EYETEAM
