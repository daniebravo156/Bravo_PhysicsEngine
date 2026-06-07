#include <windows.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <GL/glu.h> 

#include "headers/Particle.h"
#include "headers/ModelLoader.h"
#include "headers/PhysicsWorld.h"
#include "headers/ForceGenerator.h"

#include <iostream>
#include <vector>
#include <chrono> 
#include <cmath>
#include <cstdlib>
#include <ctime>

int main() {

    // user input
    int targetSparks;
    std::cout << "=== Bravo Physics Engine Phase 1 ===\n";
    std::cout << "Enter number of sparks: ";
    std::cin >> targetSparks;

    srand(static_cast<unsigned int>(time(0)));

    if (!glfwInit()) return -1;

    // window setup
    GLFWwindow* window = glfwCreateWindow(800, 800, "Bravo_PhysicsEngine - Phase 1", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    // Load Sphere Asset
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    if (!LoadMy3DModel("src/assets/sphere.obj", attrib, shapes)) {
        if (!LoadMy3DModel("assets/sphere.obj", attrib, shapes)) return -1;
    }

    // Gravity: 10 m/s^2 downwards
    PhysicsWorld world;
    GravityForceGenerator gravity(0.0f, -10.0f, 0.0f);

    // Engine States
    int viewMode = 1; // 1 = Ortho, 2 = Perspective
    bool isPaused = false;

	// Input State Trackers (to prevent rapid toggling on key hold)
    bool spacePressed = false;
    bool key1Pressed = false;
    bool key2Pressed = false;

    // Camera Orbit variables
    float camTheta = 0.0f;
    float camPhi = 0.2f;
    float camRadius = 800.0f;

    using namespace std::chrono;
    auto prev_time = high_resolution_clock::now();

    // Render Loop
    while (!glfwWindowShouldClose(window)) {

        auto curr_time = high_resolution_clock::now();
        duration<float> time_span = duration_cast<duration<float>>(curr_time - prev_time);
        float deltaTime = time_span.count();
        prev_time = curr_time;
        if (deltaTime > 0.05f) deltaTime = 0.05f;

        // Input handling

        // Play/Pause
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            if (!spacePressed) { isPaused = !isPaused; spacePressed = true; }
        }
        else { spacePressed = false; }

		// Switch to Orthographic
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
            if (!key1Pressed) { viewMode = 1; key1Pressed = true; }
        }
        else { key1Pressed = false; }

        // Switch to Perspective
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
            if (!key2Pressed) { viewMode = 2; key2Pressed = true; }
        }
        else { key2Pressed = false; }

        // WASD Camera Rotation
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camTheta -= 1.5f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camTheta += 1.5f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camPhi += 1.5f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camPhi -= 1.5f * deltaTime;

        if (camPhi > 1.5f) camPhi = 1.5f;
        if (camPhi < -1.5f) camPhi = -1.5f;

        // Particle spawner
        
		// generate new particles continuously unless pasued or targetSparks is reached
        if (!isPaused && world.particles.size() < targetSparks) {

			// Spawn bottom center with random horizontal spread
            Particle* p = new Particle(0.0f, -300.0f, 0.0f);
            world.AddParticle(p);
            world.forceRegistry.add(p, &gravity);
        }

        // PHYSICS UPDATE
        if (!isPaused) {
            world.Update(deltaTime);
        }

        // CAMERA SETUP
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        if (viewMode == 1) {

            // Left, Right, Bottom, Top, Near, Far

            // Orthographic 
			// Set a larger orthographic box to accommodate the fountain spread
            glOrtho(-400.0, 400.0, -400.0, 400.0, -2000.0, 2000.0);
        }
        else {
            // Perspective
			// FOV 60 degrees, aspect ratio 1:1, near plane 0.1, far plane 2000
            gluPerspective(60.0, 800.0 / 800.0, 0.1, 2000.0);
        }

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

		// WASD orbit camera around the fountain center
        float cX = camRadius * cos(camPhi) * sin(camTheta);
        float cY = camRadius * sin(camPhi);
        float cZ = camRadius * cos(camPhi) * cos(camTheta);
        gluLookAt(cX, cY, cZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

		// render particles
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        for (Particle* p : world.particles) {
            glPushMatrix();
            glTranslatef(p->x, p->y, p->z);

			// Scale the sphere model based on the particle's radius
			// randomized radius between 2 and 10 meters for each particle
            glScalef(p->radius, p->radius, p->radius);
            glColor3f(p->r, p->g, p->b);

            glBegin(GL_TRIANGLES);
            for (size_t s = 0; s < shapes.size(); s++) {
                for (size_t f = 0; f < shapes[s].mesh.indices.size(); f++) {
                    tinyobj::index_t idx = shapes[s].mesh.indices[f];
                    glVertex3f(
                        attrib.vertices[3 * idx.vertex_index + 0],
                        attrib.vertices[3 * idx.vertex_index + 1],
                        attrib.vertices[3 * idx.vertex_index + 2]
                    );
                }
            }
            glEnd();
            glPopMatrix();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Clean up memory before exit
    for (Particle* p : world.particles) {
        delete p;
    }

    glfwTerminate();
    return 0;
}