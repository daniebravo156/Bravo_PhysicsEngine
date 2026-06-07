#ifndef PARTICLE_H
#define PARTICLE_H

class Particle {
public:

    // Kinematics
    float x, y, z;
    float vx, vy, vz;
    float ax, ay, az;

    // Force Accumulators
    float fx, fy, fz;
    float mass;

    // Phase 1 
    float lifespan;      // 1 to 10 seconds
    float radius;        // 2 to 10 meters
    float r, g, b;       // Random colors
	bool isDestroyed;    // Flag to remove from PhysicsWorld when lifespan <= 0

    Particle(float startX, float startY, float startZ);

    void addForce(float fX, float fY, float fZ);
    void resetForce();

    void Update(float deltaTime);
};

#endif