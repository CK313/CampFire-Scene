#ifndef LIGHTING_H_
#define LIGHTING_H_

#define GLEW_STATIC
#include <GL/glew.h>
#include <glm/glm.hpp>

class Lighting {
public:
    Lighting();
    void Init();
    void Update(float time);

private:
    glm::vec3 campfirePos_;
};

#endif