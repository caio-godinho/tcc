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

namespace Simulator {
extern QString ip_address;
extern int port;
extern int packet_size;
} // namespace Simulator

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

namespace KalmanFilter {
namespace TwoD {
extern float x_p;
extern float x_r;
extern float x_sigma_a;
extern float y_p;
extern float y_r;
extern float y_sigma_a;
} // namespace TwoD
namespace Extended {
extern float x_p;
extern float x_r;
extern float x_sigma_a;
extern float y_p;
extern float y_r;
extern float y_sigma_a;
extern float theta_p;
extern float theta_r;
extern float theta_sigma_a;
} // namespace Extended
namespace Vanilla {
extern float x_p;
extern float x_r;
extern float x_sigma_a;
extern float y_p;
extern float y_r;
extern float y_sigma_a;
} // namespace Vanilla
} // namespace KalmanFilter

/// Inicializa todas as constantes a partir de Config::retrieve<…>()
void initialize();

} // namespace Const

#endif // CONSTANTS_HH
