#include "gesture.h"
#include <math.h>

// Mapea un ángulo a velocidad lineal entre VEL_MIN y VEL_MAX
static int _angleToVel(float angle) {
    float absA = fabsf(angle);
    if (absA <= DEAD_ZONE) return 0;
    float clamped = min(absA, (float)MAX_ANGLE);
    // Interpolación lineal: DEAD_ZONE→VEL_MIN, MAX_ANGLE→VEL_MAX
    float t = (clamped - DEAD_ZONE) / (MAX_ANGLE - DEAD_ZONE);
    return (int)(VEL_MIN + t * (VEL_MAX - VEL_MIN));
}

GestureResult gesture_map(float pitch, float roll) {
    GestureResult r;
    r.pitch = pitch;
    r.roll  = roll;

    float absPitch = fabsf(pitch);
    float absRoll  = fabsf(roll);

    // Zona muerta total
    if (absPitch <= DEAD_ZONE && absRoll <= DEAD_ZONE) {
        r.cmd      = 'S';
        r.velocity = 0;
        return r;
    }

    // El eje dominante determina el comando
    if (absPitch >= absRoll) {
        r.cmd      = (pitch >= 0) ? 'F' : 'B';
        r.velocity = _angleToVel(pitch);
    } else {
        r.cmd      = (roll >= 0) ? 'R' : 'L';
        r.velocity = _angleToVel(roll);
    }

    return r;
}