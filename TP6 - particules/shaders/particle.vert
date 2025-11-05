#version 430
layout (location=0) in vec3 position;

struct Particle {
    vec3 pos;
    vec3 speed;
    float age;
    float ageMax;
};

layout(std430, binding = 0) buffer Particles {
    Particle particles[];
};

uniform mat4 mvp;

// Si utilisation du temps
uniform float time = 0;

out vec3 initialVertPos;

void main(void)
{
    uint id = gl_VertexID;

    // Position 3D gardée sur le GPU et envoyée au geometry shader
    initialVertPos = position + particles[id].pos;
    
    // Position dans le viewport
    gl_Position = mvp * vec4(initialVertPos, 1.0);
}