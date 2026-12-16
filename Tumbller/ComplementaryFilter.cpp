#include "ComplementaryFilter.h"

void ComplementaryFilter::Angle(int16_t ax, int16_t ay, int16_t az,
                                int16_t gx, int16_t gy, int16_t gz,
                                float dt, float Kp, float Ki)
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
    // Filtre complémentaire du 2e ordre (correcteur PI sur l'erreur angle - accéléromètre) :
    //  - le terme Kp ramène lentement l'angle vers l'accéléromètre (passe-bas)
    //  - le terme Ki cumule l'erreur et compense le biais du gyroscope
    float error = angle - angle_acc;
    integral += Ki * error * dt;
    angle += (Gyro_x - Kp * error - integral) * dt;
  }

  // Division entière conservée volontairement (comportement identique à l'original)
  Gyro_z = -gz / 131;
}
