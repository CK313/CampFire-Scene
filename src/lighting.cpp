#include <lighting.h>
#include <cmath>

Lighting::Lighting() {
    campfirePos_ = glm::vec3(0.0f, 0.8f, 0.0f);  // campfire center in world space
}

void Lighting::Init() {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);     // auto-normalize normals after scaling
    glShadeModel(GL_SMOOTH);    // smooth shading across faces

    // GL_COLOR_MATERIAL lets glColor() still affect the lit color
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // --- GL_LIGHT0: Campfire point light (orange glow) ---
    GLfloat campfireAmbient[] = { 0.05f, 0.02f, 0.0f,  1.0f };
    GLfloat campfireDiffuse[] = { 1.0f,  0.5f,  0.0f,  1.0f };
    GLfloat campfireSpecular[] = { 0.8f,  0.4f,  0.0f,  1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, campfireAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, campfireDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, campfireSpecular);

    // Attenuation: bright up close, fades fast
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.3f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.2f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.05f);

    glEnable(GL_LIGHT0);

    // --- GL_LIGHT1: Moonlight (dim blue-white directional) ---
    GLfloat moonAmbient[] = { 0.02f, 0.02f, 0.05f, 1.0f };
    GLfloat moonDiffuse[] = { 0.1f,  0.1f,  0.2f,  1.0f };
    GLfloat moonSpecular[] = { 0.05f, 0.05f, 0.1f,  1.0f };

    glLightfv(GL_LIGHT1, GL_AMBIENT, moonAmbient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, moonDiffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, moonSpecular);

    glEnable(GL_LIGHT1);

    // Global ambient: very dark night sky
    GLfloat globalAmbient[] = { 0.03f, 0.03f, 0.05f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
}

void Lighting::Update(float time) {
    // --- Campfire flicker ---
    // Combine multiple sin waves at different frequencies for organic look
    float flicker = 1.0f
        + 0.25f * sinf(time * 7.0f)
        + 0.15f * sinf(time * 13.0f)
        + 0.10f * sinf(time * 19.0f);
    flicker = glm::clamp(flicker, 0.4f, 1.6f);

    GLfloat campfireDiffuse[] = {
        1.0f * flicker,
        0.45f * flicker,
        0.0f,
        1.0f
    };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, campfireDiffuse);

    // Position must be set here (after modelview/camera matrix is loaded)
    // w=1 means point light; w=0 would be directional
    GLfloat campfirePos[] = {
        campfirePos_.x,
        campfirePos_.y,
        campfirePos_.z,
        1.0f
    };
    glLightfv(GL_LIGHT0, GL_POSITION, campfirePos);

    // Moonlight: directional, coming from upper-left
    GLfloat moonDir[] = { -0.3f, 1.0f, -0.5f, 0.0f };  // w=0 = directional
    glLightfv(GL_LIGHT1, GL_POSITION, moonDir);
}
