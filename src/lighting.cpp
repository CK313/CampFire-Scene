#include <lighting.h>
#include <cmath>

Lighting::Lighting() {
    campfirePos_ = glm::vec3(0.0f, 0.8f, 0.0f);  // campfire center in world space
}

void Lighting::Init() {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // --- GL_LIGHT0: Campfire point light ---
    GLfloat campfireAmbient[] = { 0.08f, 0.04f, 0.0f,  1.0f };
    GLfloat campfireDiffuse[] = { 1.0f,  0.5f,  0.0f,  1.0f };
    GLfloat campfireSpecular[] = { 0.8f,  0.4f,  0.0f,  1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, campfireAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, campfireDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, campfireSpecular);

    // Reduced attenuation so light reaches the trees
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.1f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.04f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.008f);

    glEnable(GL_LIGHT0);

    // --- GL_LIGHT1: Moonlight (brighter so trees are visible) ---
    GLfloat moonAmbient[] = { 0.04f, 0.04f, 0.08f, 1.0f };
    GLfloat moonDiffuse[] = { 0.25f, 0.25f, 0.4f,  1.0f };
    GLfloat moonSpecular[] = { 0.1f,  0.1f,  0.2f,  1.0f };

    glLightfv(GL_LIGHT1, GL_AMBIENT, moonAmbient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, moonDiffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, moonSpecular);

    glEnable(GL_LIGHT1);

    // Slightly brighter global ambient so far objects aren't pitch black
    GLfloat globalAmbient[] = { 0.07f, 0.07f, 0.1f, 1.0f };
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
