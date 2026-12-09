#ifndef ComplementaryFilter_h
#define ComplementaryFilter_h

// Filtre complémentaire (accéléromètre + gyroscope) pour le MPU6050

#if defined(ARDUINO) && (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <WProgram.h>
#endif

class ComplementaryFilter
{
public:
  // Calcule l'angle d'inclinaison (en degrés) et les vitesses angulaires (en °/s)
  //   ax..gz : mesures brutes du MPU6050 (gyro à ±250 °/s -> 131 LSB/(°/s))
  //   dt     : période d'échantillonnage en secondes (0.005 s)
  //   K1     : poids de l'accéléromètre (0 < K1 < 1), ex. 0.05
  //            angle = K1 * angle_acc + (1 - K1) * (angle + gyro * dt)
  void Angle(int16_t ax, int16_t ay, int16_t az,
             int16_t gx, int16_t gy, int16_t gz,
             float dt, float K1);

  float Gyro_x = 0, Gyro_y = 0, Gyro_z = 0; // vitesses angulaires (°/s)
  float angle = 0;                          // angle filtré (°)
  float angle_acc = 0;                      // angle issu de l'accéléromètre seul (°), utile au debug

private:
  bool initialized = false; // le 1er échantillon initialise l'angle avec l'accéléromètre
};

#endif
