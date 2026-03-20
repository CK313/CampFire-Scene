
#ifndef GEOMETRY_H_
#define GEOMETRY_H_

#define GLEW_STATIC

#include <GL/glew.h>
#include <GL/glut.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

// Vertex now holds position, color, normal (for lighting), and UV (for textures)
struct Vertex {
    glm::vec3 pos_;
    glm::vec3 color_;
    glm::vec3 normal_;    // surface normal - used by OpenGL lighting
    glm::vec2 texCoord_;  // UV coordinate - used for texture mapping

    Vertex() :
        pos_(0.0f),
        color_(1.0f),
        normal_(0.0f, 1.0f, 0.0f),
        texCoord_(0.0f)
    {
    }
};

// A segment is one glBegin/glEnd block (e.g. cylinder sides, cylinder cap)
struct Segment {
    std::vector<Vertex*>* vertexAtt_;
    int RenderType_;  // GL_QUADS, GL_TRIANGLES, GL_QUAD_STRIP, etc.
};

class Geometry {
public:
    Geometry(std::string name);
    ~Geometry();

    std::string GetName(void);

    void AddSegment(int renderType);
    void AddVertex(Vertex* v, int segmentIndex = 0);

    // Render using the GL matrix stack.
    // modelMatrix  : the TRS transform for this object (pushed onto GL stack)
    // color        : override color (pass glm::vec3(-1) to use per-vertex color)
    // textureID    : OpenGL texture ID to bind (0 = no texture)
    void Render(glm::mat4 modelMatrix, glm::vec3 color, GLuint textureID = 0);

private:
    std::vector<Segment*> segments_;
    std::string name_;
};

#endif
