#include "ComplementaryFilter.h"

void ComplementaryFilter::Angle(int16_t ax, int16_t ay, int16_t az,
                                int16_t gx, int16_t gy, int16_t gz,
                                float dt, float K1)
{
  // Angle mesuré par l'accéléromètre : fiable à long terme, bruité aux vibrations
  angle_acc = atan2(ay, az) * 57.3;

  // Vitesse angulaire du gyroscope (offset de calibration conservé du code d'origine)
  Gyro_x = (gx - 128.1) / 131;

  // Au tout premier échantillon, on part de l'angle accéléromètre
  // (évite une longue convergence depuis 0° si le robot ne démarre pas à plat)
  if (!initialized)
  {
    angle = angle_acc;
    initialized = true;
  }
  else
  {
    // Filtre complémentaire :
    //  - gyro intégré (précis à court terme, mais dérive) -> passe-haut
    //  - accéléromètre (bruité mais sans dérive)          -> passe-bas
    angle = K1 * angle_acc + (1 - K1) * (angle + Gyro_x * dt);
  }

  // Division entière conservée volontairement (comportement identique à l'original)
  Gyro_z = -gz / 131;
}
