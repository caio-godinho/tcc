#include "constants.h"
#include "parser/parser.h"

namespace Const {

// Definições de todas as variáveis (sem const)
QString Vision::ip_address;
int Vision::port;
int Vision::packet_size;

float Physics::ball_radius;
float Physics::robot_radius;
float Physics::minimum_ball_velocity_to_consider_movement;

int System::thread_frequency;
int System::invalid_id;
int System::max_robots;

// Função que efetivamente busca todos os valores em Config e atribui
void initialize() {
  // Vision
  Vision::ip_address =
      Config::retrieve<QString>(Config::CONFIGS["referee"]["ip_address"]);
  Vision::port = Config::retrieve<int>(Config::CONFIGS["referee"]["port"]);
  Vision::packet_size =
      Config::retrieve<int>(Config::CONFIGS["referee"]["packet_size"]);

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
}

} // namespace Const
