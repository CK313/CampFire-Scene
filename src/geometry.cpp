#include <geometry.h>
#include <glm/gtc/type_ptr.hpp>

Geometry::Geometry(std::string name) : name_(name) {}

Geometry::~Geometry() {
    for (auto it = segments_.begin(); it != segments_.end(); ++it) {
        delete (*it);
    }
    segments_.clear();
}

void Geometry::AddSegment(int renderType) {
    Segment* segment = new Segment();
    segment->RenderType_ = renderType;
    segment->vertexAtt_ = new std::vector<Vertex*>();
    segments_.push_back(segment);
}

void Geometry::AddVertex(Vertex* v, int segmentIndex) {
    segments_.at(segmentIndex)->vertexAtt_->push_back(v);
}

void Geometry::Render(glm::mat4 modelMatrix, glm::vec3 color, GLuint textureID) {

    // Push the current modelview matrix and multiply by this object's model transform.
    // OpenGL will then handle: view * model for every vertex AND correctly
    // transform normals - which is required for lighting to work properly.
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glMultMatrixf(glm::value_ptr(modelMatrix));

    // Bind texture if one is provided
    if (textureID != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }

    for (int i = 0; i < (int)segments_.size(); i++) {
        glBegin(segments_[i]->RenderType_);

        for (int j = 0; j < (int)segments_[i]->vertexAtt_->size(); j++) {
            Vertex* v = segments_[i]->vertexAtt_->at(j);

            // Normal - OpenGL uses this for lighting calculations
            glNormal3fv(glm::value_ptr(v->normal_));

            // Texture coordinate - used when a texture is bound
            if (textureID != 0) {
                glTexCoord2fv(glm::value_ptr(v->texCoord_));
            }

            // Color: use override color if provided, otherwise use per-vertex color
            glm::vec3 renderColor = (color.x == -1.0f) ? v->color_ : color;
            glColor3fv(glm::value_ptr(renderColor));

            // Position in model space - OpenGL transforms it using the matrix stack
            glVertex3fv(glm::value_ptr(v->pos_));
        }

        glEnd();
    }

    // Unbind texture
    if (textureID != 0) {
        glDisable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    // Restore the modelview matrix to what it was before this object
    glPopMatrix();
}

std::string Geometry::GetName(void) {
    return name_;
}