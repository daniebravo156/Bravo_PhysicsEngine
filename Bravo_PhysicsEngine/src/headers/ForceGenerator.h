#ifndef FORCE_GENERATOR_H
#define FORCE_GENERATOR_H

#include "Particle.h"

class ForceGenerator {
public:
    virtual void updateForce(Particle* particle, float time) = 0;
};

class GravityForceGenerator : public ForceGenerator {
private:
    float gx, gy, gz;
public:
    GravityForceGenerator(float x, float y, float z) : gx(x), gy(y), gz(z) {}

    void updateForce(Particle* particle, float time) override {
        if (particle->mass <= 0.0f) return;
        // F = m * a
        particle->addForce(particle->mass * gx, particle->mass * gy, particle->mass * gz);
    }
};

#endif