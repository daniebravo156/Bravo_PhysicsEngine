#ifndef PHYSICS_WORLD_H
#define PHYSICS_WORLD_H

#include <list>
#include "Particle.h"
#include "ForceRegistry.h"

class PhysicsWorld {
public:
    std::list<Particle*> particles;
    ForceRegistry forceRegistry;

    void AddParticle(Particle* particle) {
        particles.push_back(particle);
    }

    void Update(float time) {

        // Remove dead particles (Lifespan <= 0)
        auto it = particles.begin();
        while (it != particles.end()) {
            if ((*it)->isDestroyed) {
                forceRegistry.removeParticle(*it);
                delete* it; // free memory
                it = particles.erase(it);
            }
            else {
                ++it;
            }
        }

        // Clear accumulators
        for (Particle* p : particles) {
            p->resetForce();
        }

        // Apply Forces
        forceRegistry.updateForces(time);

		// Update Kinematics and Lifespan
        for (Particle* p : particles) {
            p->Update(time);
        }
    }
};

#endif