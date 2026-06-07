#include "headers/Particle.h"
#include <cstdlib>

Particle::Particle(float startX, float startY, float startZ)
    : x(startX), y(startY), z(startZ),
    ax(0.0f), ay(0.0f), az(0.0f),
    fx(0.0f), fy(0.0f), fz(0.0f), mass(1.0f), isDestroyed(false) {

    // Fountain Firework Velocity
    vx = (rand() % 160) - 80.0f; // Random horizontal spread (-80 to 80)
    vy = 150.0f + (rand() % 150); // Upward blast (150 to 300)
    vz = (rand() % 160) - 80.0f; // Random depth spread

    //  constraints
    lifespan = 1.0f + (rand() % 10); // 1 to 10 seconds
    radius = 2.0f + (rand() % 9);    // 2 to 10 meters

    // Random colors
    r = (rand() % 100) / 100.0f;
    g = (rand() % 100) / 100.0f;
    b = (rand() % 100) / 100.0f;
}

void Particle::addForce(float fX, float fY, float fZ) {
    fx += fX; fy += fY; fz += fZ;
}

void Particle::resetForce() {
    fx = 0.0f; fy = 0.0f; fz = 0.0f;
}

void Particle::Update(float deltaTime) {

    // Deduct lifespan per second on screen
    lifespan -= deltaTime;
    if (lifespan <= 0.0f) {
        isDestroyed = true; // Mark for deletion by PhysicsWorld
        return;
    }

    // (a = F/m)
    if (mass > 0.0f) {
        ax = fx / mass;
        ay = fy / mass;
        az = fz / mass;
    }

    vx += ax * deltaTime;
    vy += ay * deltaTime;
    vz += az * deltaTime;

    x += vx * deltaTime;
    y += vy * deltaTime;
    z += vz * deltaTime;
}