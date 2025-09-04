class Ball {
public:
  Ball();
  ~Ball();

private:
  // Confidence in [0-1] of the detection
  float confidence;
  int area;
  // X-coordinate in [mm]
  float x;
  // Y-coordinate in [mm]
  float y;
  // Z-coordinate in [mm]
  // Not supported by ssl-vision, but might be set by simulators
  float z;
};
