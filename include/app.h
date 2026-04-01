
#ifndef APP_H_
#define APP_H_

#define GLEW_STATIC
#include <GL/glew.h>
#include <GL/glut.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <iostream>
#include <vector>

#include <geometry_manager.h>
#include <scene_node.h>
#include <camera.h>
#include <texture_manager.h>
#include <lighting.h>
#include <particle_system.h>

enum RenderType { WIREFRAME, FILL };

class OpenGLApp {
public:
    int Init(int argc, char** argv);

    SceneNode* GetSceneNode(std::string name);

    // Scene objects
    std::vector<SceneNode*> nodes;

    // Subsystems
    Camera* camera_;
    GeometryManager* manager_;
    TextureManager* texManager_;
    Lighting* lighting_;
    ParticleSystem* fireParticles_;
    ParticleSystem* smokeParticles_;
    ParticleSystem* emberParticles_;
    GLuint particleTexID_;
    GLuint fireParticleTexID_;

    // Window state
    int        window_width_;
    int        window_height_;
    int        window_id_;
    RenderType renderType;

private:
    void PrintOpenGLStats();
};

// Global frame counter and app instance (required for GLUT callbacks)
static int        numFrames = 0;
static OpenGLApp* instance_ = nullptr;

// GLUT callbacks
void RenderCallback();
void ResizeCallback(int width, int height);
void KeyboardInputCallback(unsigned char key, int x, int y);
void SpecialKeyInputCallback(int key, int x, int y);
void TimerCallback(int value);
void MouseMotionCallback(int x, int y);
void MouseMotionCallback(int x, int y);
void MouseWheelCallback(int wheel, int direction, int x, int y);


#endif
