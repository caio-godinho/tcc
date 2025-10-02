#ifndef BALL_H
#define BALL_H

#include "include/worldstate/gameobject.h"
#include <GEARSystem/Types/velocity.hh>

class Ball : public GameObject {
public:
  Ball();
  Ball(float confidence, Position pos, Velocity vel, int area);
  ~Ball();

  // --- Getter Methods ---

  /**
   * @brief Gets the area of the ball detection in pixels.
   * @return The area in pixels.
   */
  int getArea() const;

  // --- Setter Methods ---

  /**
   * @brief Sets the area of the ball detection.
   * @param a The area in pixels.
   */
  void setArea(int a);

private:
  // Only ball-specific attributes remain
  int _area;
};

#endif // BALL_H
