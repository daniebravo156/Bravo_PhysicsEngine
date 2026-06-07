#ifndef FORCE_REGISTRY_H
#define FORCE_REGISTRY_H

#include <vector>
#include <algorithm>
#include "Particle.h"
#include "ForceGenerator.h"

class ForceRegistry {
protected:
    struct ParticleForceRegistration {
        Particle* particle;
        ForceGenerator* generator;
    };
    std::vector<ParticleForceRegistration> registry;

public:
    void add(Particle* particle, ForceGenerator* generator) {
        registry.push_back({ particle, generator });
    }

    void removeParticle(Particle* particle) {
		// Clean up registry when a particle dies //aka when windows closes
        registry.erase(
            std::remove_if(registry.begin(), registry.end(),
                [particle](const ParticleForceRegistration& reg) {
                    return reg.particle == particle;
                }),
            registry.end());
    }

    void updateForces(float time) {
        for (auto& reg : registry) {
            reg.generator->updateForce(reg.particle, time);
        }
    }
};

#endif