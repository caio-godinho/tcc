// constants.hh
#ifndef CONSTANTS_HH
#define CONSTANTS_HH

#include <QString>

namespace Const {

// Vision communication
namespace Vision {
extern QString ip_address;
extern int port;
extern int packet_size;
} // namespace Vision

// Physical properties
namespace Physics {
extern float ball_radius;
extern float robot_radius;
extern float minimum_ball_velocity_to_consider_movement;
} // namespace Physics

// System configuration
namespace System {
extern int thread_frequency;
extern int invalid_id;
extern int max_robots;
} // namespace System

/// Inicializa todas as constantes a partir de Config::retrieve<…>()
void initialize();

} // namespace Const

#endif // CONSTANTS_HH
