
#include <scene_node.h>

SceneNode::SceneNode(std::string name) {
    name_ = name;
    geometry_ = nullptr;
    textureID_ = 0;        // no texture by default
    translation_ = glm::vec3(0.0f);
    orientation_ = glm::quat();
    scale_ = glm::vec3(1.0f);
    color_ = glm::vec3(-1.0f);  // -1 means use per-vertex color
    parent_ = nullptr;
}

void SceneNode::Render() {
    Render(glm::mat4(1.0f));
}

void SceneNode::Render(glm::mat4 parentTransform) {
    // Build local TRS transform
    glm::mat4 T = glm::translate(glm::mat4(1.0f), translation_);
    glm::mat4 R = glm::mat4_cast(orientation_);
    glm::mat4 S = glm::scale(glm::mat4(1.0f), scale_);
    glm::mat4 localTransform = T * R * S;

    // Combine with parent transform (world space)
    glm::mat4 worldTransform = parentTransform * localTransform;

    // Render this node's geometry with its texture
    if (geometry_ != nullptr) {
        geometry_->Render(worldTransform, color_, textureID_);
    }

    // Recursively render all children
    for (int i = 0; i < (int)children_.size(); i++) {
        children_[i]->Render(worldTransform);
    }
}

void SceneNode::SetGeometry(Geometry* geom) { geometry_ = geom; }
void SceneNode::SetColor(glm::vec3 color) { color_ = color; }
void SceneNode::SetTranslation(glm::vec3 trans) { translation_ = trans; }
void SceneNode::SetScale(glm::vec3 scale) { scale_ = scale; }
void SceneNode::SetTexture(GLuint texID) { textureID_ = texID; }

void SceneNode::SetRotation(float angle, glm::vec3 axis) {
    axis = glm::normalize(axis);
    orientation_ = glm::normalize(glm::angleAxis(angle, axis));
}

void SceneNode::Translate(glm::vec3 trans) {
    translation_ += trans;
}

void SceneNode::Rotate(float angle, glm::vec3 axis) {
    axis = glm::normalize(axis);
    orientation_ = glm::normalize(orientation_ * glm::angleAxis(angle, axis));
}

std::string SceneNode::GetName(void) { return name_; }

void SceneNode::AddChild(SceneNode* child) {
    children_.push_back(child);
    child->SetParent(this);
}

void SceneNode::SetParent(SceneNode* parent) {
    parent_ = parent;
}
