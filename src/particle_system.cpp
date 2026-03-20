#include <particle_system.h>

// Phase 8: full particle system implementation goes here.

ParticleSystem::ParticleSystem(glm::vec3 origin, int maxParticles, ParticleType type)
    : origin_(origin), type_(type), spawnAccumulator_(0.0f), spawnRate_(30.0f)
{
    particles_.resize(maxParticles);
    for (auto& p : particles_) p.active = false;
}

void ParticleSystem::SetOrigin(glm::vec3 origin) {
    origin_ = origin;
}

void ParticleSystem::SpawnParticle(Particle& p) {
    // TODO (Phase 8): randomize position, velocity, color, life by type
    p.active = false;
}

void ParticleSystem::Update(float dt) {
    // TODO (Phase 8): spawn new particles, move active ones, kill expired ones
}

void ParticleSystem::Render(glm::mat4 viewMatrix, GLuint textureID) {
    // TODO (Phase 8): billboard rendering with blending
}
