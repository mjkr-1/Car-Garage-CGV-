#include <assert.h>
#include <stdio.h>
#include "../race_physics.h"

static float simulation(float accel, float top, int nitro) {
    float speed = 0.0f, distance = 0.0f, seconds = 0.0f;
    while (distance < 402.0f && seconds < 100.0f) {
        speed = garage_step_speed(speed, accel, top, nitro, 0.016f);
        distance = garage_step_distance(distance, speed, 0.016f);
        seconds += 0.016f;
    }
    assert(distance >= 402.0f);
    return seconds;
}
int main(void) {
    float street = simulation(50.0f, 190.0f, 0);
    float sport = simulation(66.0f, 235.0f, 0);
    float track = simulation(84.0f, 265.0f, 0);
    float track_nitro = simulation(84.0f, 265.0f, 1);
    assert(track_nitro < track && track < sport && sport < street);
    assert(garage_step_speed(20.0f, 50.0f, 190.0f, 0, -1.0f) == 20.0f);
    assert(garage_step_distance(10.0f, 36.0f, 1.0f) > 19.99f);
    puts("NIGHTSHIFT v3 - 402 m headless simulation");
    printf("STREET       %.2f s\nSPORT        %.2f s\nTRACK        %.2f s\nTRACK+NITRO  %.2f s\n",street,sport,track,track_nitro);
    puts("PASS: profile ordering, nitro effect, delta-time guards and distance conversion");
    return 0;
}
