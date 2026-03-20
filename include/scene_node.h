
#ifndef SCENE_NODE_H_
#define SCENE_NODE_H_

#define GLEW_STATIC
#include <GL/glew.h>

#include <geometry.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

class SceneNode {
public:
    SceneNode(std::string name);

    void SetGeometry(Geometry* geom);
    void SetColor(glm::vec3 color);
    void SetTranslation(glm::vec3 trans);
    void SetRotation(float angle, glm::vec3 axis);
    void SetScale(glm::vec3 scale);
    void SetTexture(GLuint texID);   // NEW: assign a texture to this node

    void Translate(glm::vec3 trans);
    void Rotate(float angle, glm::vec3 axis);

    void Render();
    void Render(glm::mat4 parentTransform);

    std::string GetName(void);
    SceneNode* GetParent() { return parent_; }

    void AddChild(SceneNode* child);
    void SetParent(SceneNode* parent);

private:
    Geometry* geometry_;
    GLuint     textureID_;   // NEW: OpenGL texture ID (0 = no texture)

    glm::vec3  translation_;
    glm::vec3  color_;
    glm::vec3  scale_;
    glm::quat  orientation_;
    std::string name_;

    SceneNode* parent_;
    std::vector<SceneNode*> children_;
};

#endif