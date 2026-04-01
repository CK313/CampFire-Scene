#include <particle_system.h>
#include <cstdlib>

static float RandF(float lo, float hi) {
    return lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
}

ParticleSystem::ParticleSystem(glm::vec3 origin, int maxParticles, ParticleType type)
    : origin_(origin), type_(type), spawnAccumulator_(0.0f), spawnRate_(50.0f)
{
    if (type_ == EMBER) spawnRate_ = 25.0f;  // sparse sparks
    particles_.resize(maxParticles);
    for (auto& p : particles_) p.active = false;
}

void ParticleSystem::SetOrigin(glm::vec3 origin) {
    origin_ = origin;
}

void ParticleSystem::SpawnParticle(Particle& p) {
    if (type_ == FIRE) {
        p.position = origin_ + glm::vec3(RandF(-0.3f, 0.3f), 0.0f, RandF(-0.3f, 0.3f));
        p.velocity = glm::vec3(RandF(-0.3f, 0.3f), RandF(1.5f, 3.0f), RandF(-0.3f, 0.3f));
        p.color = glm::vec4(1.0f, RandF(0.3f, 0.7f), 0.0f, 1.0f);
        p.maxLife = RandF(0.4f, 1.0f);
        p.size = RandF(0.15f, 0.35f);
    }
    else if (type_ == SMOKE) {
        p.position = origin_ + glm::vec3(RandF(-0.4f, 0.4f), 0.0f, RandF(-0.4f, 0.4f));
        p.velocity = glm::vec3(RandF(-0.15f, 0.15f), RandF(0.4f, 0.9f), RandF(-0.15f, 0.15f));
        float v = RandF(0.35f, 0.55f);
        p.color = glm::vec4(v, v, v, RandF(0.12f, 0.22f));
        p.maxLife = RandF(2.0f, 4.0f);
        p.size = RandF(0.25f, 0.55f);
    }
    else {  // EMBER
        p.position = origin_ + glm::vec3(RandF(-0.3f, 0.3f), 0.0f, RandF(-0.3f, 0.3f));
        p.velocity = glm::vec3(RandF(-1.2f, 1.2f), RandF(3.0f, 9.0f), RandF(-1.2f, 1.2f));
        p.color = glm::vec4(1.0f, RandF(0.5f, 1.0f), 0.0f, 1.0f);
        p.maxLife = RandF(0.5f, 1.5f);
        p.size = RandF(0.12f, 0.25f);   // was 0.04-0.09, now much larger
    }
    p.life = p.maxLife;
    p.active = true;
}

void ParticleSystem::Update(float dt) {
    spawnAccumulator_ += dt;
    float interval = 1.0f / spawnRate_;
    while (spawnAccumulator_ >= interval) {
        spawnAccumulator_ -= interval;
        for (auto& p : particles_) {
            if (!p.active) { SpawnParticle(p); break; }
        }
    }

    for (auto& p : particles_) {
        if (!p.active) continue;
        p.life -= dt;
        if (p.life <= 0.0f) { p.active = false; continue; }

        p.position += p.velocity * dt;
        float ratio = p.life / p.maxLife;

        if (type_ == FIRE) {
            p.color.g = ratio * RandF(0.2f, 0.5f);
            p.color.a = ratio;
            p.size *= (1.0f - dt * 1.5f);
            if (p.size < 0.01f) p.size = 0.01f;
        }
        else if (type_ == SMOKE) {
            p.color.a = ratio * 0.18f;
            p.size += dt * 0.3f;
        }
        else {  // EMBER
            // Gravity slows upward velocity
            p.velocity.y -= 4.0f * dt;
            // Fade: orange -> red -> gone
            p.color.g = ratio * 0.4f;
            p.color.r = ratio * 0.9f + 0.1f;
            p.color.a = ratio * ratio;  // fast fade at end
            // Shrink as they die
            p.size = p.size * (0.5f + ratio * 0.5f);
            if (p.size < 0.01f) p.size = 0.01f;
        }
    }
}

void ParticleSystem::Render(glm::mat4 viewMatrix, GLuint textureID) {
    glm::vec3 camRight(viewMatrix[0][0], viewMatrix[1][0], viewMatrix[2][0]);
    glm::vec3 camUp(viewMatrix[0][1], viewMatrix[1][1], viewMatrix[2][1]);

    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);

    if (type_ == FIRE)
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    else
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindTexture(GL_TEXTURE_2D, textureID);
    glBegin(GL_QUADS);
    for (const auto& p : particles_) {
        if (!p.active) continue;
        glColor4f(p.color.r, p.color.g, p.color.b, p.color.a);

        // Fire particles are elongated vertically; embers and smoke stay square
        float hw = p.size;                                          // half-width
        float hh = (type_ == FIRE) ? p.size * 2.2f : p.size;      // half-height

        glm::vec3 bl = p.position - camRight * hw - camUp * hh;
        glm::vec3 br = p.position + camRight * hw - camUp * hh;
        glm::vec3 tr = p.position + camRight * hw + camUp * hh;
        glm::vec3 tl = p.position - camRight * hw + camUp * hh;

        glTexCoord2f(0, 0); glVertex3f(bl.x, bl.y, bl.z);
        glTexCoord2f(1, 0); glVertex3f(br.x, br.y, br.z);
        glTexCoord2f(1, 1); glVertex3f(tr.x, tr.y, tr.z);
        glTexCoord2f(0, 1); glVertex3f(tl.x, tl.y, tl.z);
    }
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glPopAttrib();
}