
#include <texture_manager.h>
#include <SOIL/SOIL.h>
#include <iostream>

GLuint TextureManager::LoadTexture(const std::string& name, const std::string& filePath) {
    GLuint texID = SOIL_load_OGL_texture(
        filePath.c_str(),
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_NTSC_SAFE_RGB
    );

    if (texID == 0) {
        std::cout << "[TextureManager] Failed to load: " << filePath << std::endl;
        std::cout << "[TextureManager] SOIL error: " << SOIL_last_result() << std::endl;
        return 0;
    }

    // Set wrapping and filtering
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    textures_[name] = texID;
    std::cout << "[TextureManager] Loaded: " << name << " (ID=" << texID << ")" << std::endl;
    return texID;
}

GLuint TextureManager::GetTexture(const std::string& name) {
    auto it = textures_.find(name);
    if (it != textures_.end()) return it->second;
    return 0;
}