#include "constants.h"
#include "parser/parser.h"
#include "src/filters/kalmanfilters/kalmanfilter.h"

namespace Const {

// Vision communication
namespace Vision {
QString ip_address;
int port;
int packet_size;
} // namespace Vision

namespace Simulator {
QString ip_address;
int port;
int packet_size;
} // namespace Simulator

// Physical properties
namespace Physics {
float ball_radius;
float robot_radius;
float minimum_ball_velocity_to_consider_movement;
} // namespace Physics

// System configuration
namespace System {
int thread_frequency;
int invalid_id;
int max_robots;
} // namespace System

namespace KalmanFilter {
namespace TwoD {
float x_p;
float x_r;
float x_sigma_a;
float y_p;
float y_r;
float y_sigma_a;
} // namespace TwoD
namespace Extended {
float x_p;
float x_r;
float x_sigma_a;
float y_p;
float y_r;
float y_sigma_a;
float theta_p;
float theta_r;
float theta_sigma_a;
} // namespace Extended
namespace Vanilla {
float x_p;
float x_r;
float x_sigma_a;
float y_p;
float y_r;
float y_sigma_a;
} // namespace Vanilla
} // namespace KalmanFilter

// Função que efetivamente busca todos os valores em Config e atribui
void initialize() {
  // Vision
  Vision::ip_address =
      Config::retrieve<QString>(Config::CONFIGS["vision"]["ip_address"]);
  Vision::port = Config::retrieve<int>(Config::CONFIGS["vision"]["port"]);
  Vision::packet_size =
      Config::retrieve<int>(Config::CONFIGS["vision"]["packet_size"]);

  // Simulator
  Simulator::ip_address =
      Config::retrieve<QString>(Config::CONFIGS["simulator"]["ip_address"]);
  Simulator::port = Config::retrieve<int>(Config::CONFIGS["simulator"]["port"]);
  Simulator::packet_size =
      Config::retrieve<int>(Config::CONFIGS["simulator"]["packet_size"]);

  // Physics
  Physics::ball_radius =
      Config::retrieve<float>(Config::CONFIGS["physics"]["ball_radius"]);
  Physics::robot_radius =
      Config::retrieve<float>(Config::CONFIGS["physics"]["robot_radius"]);
  Physics::minimum_ball_velocity_to_consider_movement = Config::retrieve<float>(
      Config::CONFIGS["physics"]["minimum_ball_velocity_to_consider_movement"]);

  // System
  System::thread_frequency =
      Config::retrieve<int>(Config::CONFIGS["system"]["thread_frequency"]);
  System::invalid_id =
      Config::retrieve<int>(Config::CONFIGS["system"]["invalid_id"]);
  System::max_robots =
      Config::retrieve<int>(Config::CONFIGS["system"]["max_robots"]);

  // KalmanFilter TwoD
  KalmanFilter::TwoD::x_p =
      Config::retrieve<float>(Config::CONFIGS["kalmanfilter"]["twod"]["x_p"]);
  KalmanFilter::TwoD::x_r =
      Config::retrieve<float>(Config::CONFIGS["kalmanfilter"]["twod"]["x_r"]);
  KalmanFilter::TwoD::x_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["twod"]["x_sigma_a"]);
  KalmanFilter::TwoD::y_p =
      Config::retrieve<float>(Config::CONFIGS["kalmanfilter"]["twod"]["y_p"]);
  KalmanFilter::TwoD::y_r =
      Config::retrieve<float>(Config::CONFIGS["kalmanfilter"]["twod"]["y_r"]);
  KalmanFilter::TwoD::y_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["twod"]["y_sigma_a"]);

  // KalmanFilter Extended
  KalmanFilter::Extended::x_p = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["x_p"]);
  KalmanFilter::Extended::x_r = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["x_r"]);
  KalmanFilter::Extended::x_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["x_sigma_a"]);
  KalmanFilter::Extended::y_p = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["y_p"]);
  KalmanFilter::Extended::y_r = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["y_r"]);
  KalmanFilter::Extended::y_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["y_sigma_a"]);
  KalmanFilter::Extended::theta_p = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["theta_p"]);
  KalmanFilter::Extended::theta_r = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["theta_r"]);
  KalmanFilter::Extended::theta_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["extended"]["theta_sigma_a"]);

  // KalmanFilter Vanilla
  KalmanFilter::Vanilla::x_p = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["vanilla"]["x_p"]);
  KalmanFilter::Vanilla::x_r = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["vanilla"]["x_r"]);
  KalmanFilter::Vanilla::x_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["vanilla"]["x_sigma_a"]);
  KalmanFilter::Vanilla::y_p = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["vanilla"]["y_p"]);
  KalmanFilter::Vanilla::y_r = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["vanilla"]["y_r"]);
  KalmanFilter::Vanilla::y_sigma_a = Config::retrieve<float>(
      Config::CONFIGS["kalmanfilter"]["vanilla"]["y_sigma_a"]);
}

} // namespace Const
