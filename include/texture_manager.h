#ifndef TEXTURE_MANAGER_H_
#define TEXTURE_MANAGER_H_

#define GLEW_STATIC
#include <GL/glew.h>
#include <string>
#include <map>

class TextureManager {
public:
    // Load an image file into an OpenGL texture and store it by name.
    // Returns the OpenGL texture ID (0 on failure).
    GLuint LoadTexture(const std::string& name, const std::string& filePath);

    // Retrieve a previously loaded texture by name (returns 0 if not found).
    GLuint GetTexture(const std::string& name);

private:
    std::map<std::string, GLuint> textures_;
};

#endif