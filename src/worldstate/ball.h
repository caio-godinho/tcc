#ifndef BALL_H
#define BALL_H

class Ball {
public:
  // Constructor
  Ball();
  // Destructor
  ~Ball();

  // --- Getter Methods ---

  // Gets the confidence of the detection.
  // @return The confidence value in the range [0, 1].
  float getConfidence() const;

  // Gets the area of the ball detection in pixels.
  // @return The area in pixels.
  int getArea() const;

  // Gets the X-coordinate of the ball.
  // @return The X-coordinate in millimeters.
  float getX() const;

  // Gets the Y-coordinate of the ball.
  // @return The Y-coordinate in millimeters.
  float getY() const;

  // Gets the Z-coordinate of the ball.
  // @return The Z-coordinate in millimeters.
  float getZ() const;

  // --- Setter Methods ---

  // Sets the confidence of the detection.
  // @param conf The confidence value, typically in [0, 1].
  void setConfidence(float conf);

  // Sets the area of the ball detection.
  // @param a The area in pixels.
  void setArea(int a);

  // Sets the X-coordinate of the ball.
  // @param x_coord The X-coordinate in millimeters.
  void setX(float x_coord);

  // Sets the Y-coordinate of the ball.
  // @param y_coord The Y-coordinate in millimeters.
  void setY(float y_coord);

  // Sets the Z-coordinate of the ball.
  // @param z_coord The Z-coordinate in millimeters.
  void setZ(float z_coord);

private:
  // Confidence in [0-1] of the detection
  float _confidence;
  int _area;
  // X-coordinate in [mm]
  float _x;
  // Y-coordinate in [mm]
  float _y;
  // Z-coordinate in [mm]
  // Not supported by ssl-vision, but might be set by simulators
  float _z;
};

#endif // BALL_H
