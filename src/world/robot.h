
class Robot {
public:
  Robot();
  ~Robot();

private:
  // Confidence in [0-1] of the detection
  float confidence;
  // Id of the robot
  int robot_id;
  // X-coordinate in [mm]
  float x;
  // Y-coordinate in [mm]
  float y;
  // Orientation in [rad]
  float orientation;
  // Height, as configured in ssl-vision for the respective team
  float height;
};
