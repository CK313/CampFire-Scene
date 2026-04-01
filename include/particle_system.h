#ifndef PARTICLE_SYSTEM_H_
#define PARTICLE_SYSTEM_H_

#define GLEW_STATIC
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

enum ParticleType { FIRE, SMOKE, EMBER };

struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec4 color;     // RGBA - alpha used for fade-out
    float     life;      // remaining lifetime in seconds
    float     maxLife;   // initial lifetime
    float     size;      // billboard quad half-size
    bool      active;
};

class ParticleSystem {
public:
    ParticleSystem(glm::vec3 origin, int maxParticles, ParticleType type);

    // Advance all particles by dt seconds (spawn, move, fade, kill).
    void Update(float dt);

    // Draw all active particles as camera-facing billboards.
    void Render(glm::mat4 viewMatrix, GLuint textureID);

    void SetOrigin(glm::vec3 origin);

private:
    void SpawnParticle(Particle& p);

    std::vector<Particle> particles_;
    glm::vec3             origin_;
    ParticleType          type_;
    float                 spawnAccumulator_;
    float                 spawnRate_;
};

#endif