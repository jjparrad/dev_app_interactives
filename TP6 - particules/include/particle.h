#ifndef PARTICLE_H
#define PARTICLE_H
#include <QVector3D>
#include <cmath>
#include <iostream>
struct Particle {
    QVector3D pos;
    QVector3D speed;
    float age = 0;
    float ageMax = 100;
    float gravity = -9.8f;


    void init() {
        pos = QVector3D(0.0, 0.0, 0.0);
        float angle = 2.0 * M_PI * rand() / RAND_MAX;
        float norm = 0.04 * rand() / RAND_MAX;
        speed = QVector3D(norm * cos(angle), norm * sin(angle), 4.0 * rand() / static_cast<float>(RAND_MAX));
        age = 0.0f;
        ageMax = 2.0f + (2.0f * rand() / float(RAND_MAX));
    }

    void animate(int deltaTime) {
        float dt = deltaTime / 1000.0f;


        speed[2] += gravity * dt;
        pos += speed * dt;

        if (pos[2] < 0.0f) {
            speed[2] = -0.8f * speed[2];
            pos[2] = 0.0f;
        }

        age += dt;
        if (age >= ageMax) {
            init();
        }
    }
};

#endif // PARTICLE_H
