#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <GEARSystem/Types/position.hh>
#include <GEARSystem/Types/velocity.hh>

class GameObject {
public:
  GameObject();
  GameObject(float conf, Position pos, Velocity vel);
  virtual ~GameObject();

  // --- Common Getter Methods ---

  /**
   * @brief Gets the confidence of the detection.
   * @return The confidence value in the range [0, 1].
   */
  float getConfidence() const;

  /**
   * @brief Gets the position of the game object.
   * @return The position with coordinates in [m].
   */
  Position getPosition() const;

  /**
   * @brief Gets the 2D velocity of the game object.
   * @return The velocity with value in [m/s].
   */
  Velocity getVelocity() const;

  // --- Common Setter Methods ---

  /**
   * @brief Sets the confidence of the detection.
   * @param conf The confidence value, typically in [0, 1].
   */
  void setConfidence(float conf);

  /**
   * @brief Sets the X and Y-coordinate of the game object.
   * @param pos The position with coordinates in [m].
   */
  void setPosition(Position pos);

  void setPositionUnknown();

  void setPositionKnown();

  /**
   * @brief Sets the 2D velocity of the game object.
   * @param vel The velocity with value in [m/s].
   */
  void setVelocity(Velocity vel);

protected:
  // Common attributes are 'protected' so derived classes can access them
  float _confidence;
  Position _position;
  Velocity _velocity;
};

#endif // GAMEOBJECT_H
