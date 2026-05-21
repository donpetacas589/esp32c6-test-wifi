#pragma once
#include "config.h"

struct GestureResult {
    char  cmd;       // 'F','B','L','R','S'
    int   velocity;  // 0-255 proporcional al ángulo
    float pitch;     // inclinación adelante/atrás (°)
    float roll;      // inclinación izquierda/derecha (°)
};

/**
 * Mapea pitch y roll a un comando + velocidad proporcional.
 *
 * Ejes (mano con palma hacia abajo, dedos al frente):
 *   pitch > 0 → muñeca inclinada hacia adelante → F
 *   pitch < 0 → muñeca inclinada hacia atrás    → B
 *   roll  > 0 → muñeca inclinada a la derecha   → R
 *   roll  < 0 → muñeca inclinada a la izquierda → L
 *
 * Prioridad: el eje con mayor inclinación absoluta gana.
 * Zona muerta: ±DEAD_ZONE grados → S (stop)
 * Velocidad: lineal entre VEL_MIN (en DEAD_ZONE) y VEL_MAX (en MAX_ANGLE)
 */
GestureResult gesture_map(float pitch, float roll);