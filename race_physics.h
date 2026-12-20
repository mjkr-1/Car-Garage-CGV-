#ifndef NIGHTSHIFT_RACE_PHYSICS_H
#define NIGHTSHIFT_RACE_PHYSICS_H
/* Headless, deterministic 402-metre race simulation helpers.
 * speed in km/h, acceleration in km/h/s, elapsed seconds in s.
 * Standalone C11; used by both OpenGL GUI and the console tests. */
static inline float garage_step_speed(float current_kmh, float acceleration_kmh_s,
                                      float speed_limit_kmh, int nitro, float dt_s) {
    float result;
    if (dt_s <= 0.0f) return current_kmh;
    result = current_kmh + acceleration_kmh_s * (nitro ? 1.48f : 1.0f) * dt_s;
    if (result > speed_limit_kmh + (nitro ? 45.0f : 0.0f))
        result = speed_limit_kmh + (nitro ? 45.0f : 0.0f);
    if (result < 0.0f) result = 0.0f;
    return result;
}
static inline float garage_step_distance(float metres, float speed_kmh, float dt_s) {
    if (dt_s <= 0.0f) return metres;
    return metres + (speed_kmh / 3.6f) * dt_s;
}
#endif
