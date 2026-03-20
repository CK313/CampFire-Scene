
#ifndef SCENE_BUILDER_H_
#define SCENE_BUILDER_H_

#include <geometry_manager.h>
#include <scene_node.h>
#include <texture_manager.h>
#include <vector>

class SceneBuilder {
public:
    // Creates all geometry primitives and scene nodes for the campfire scene.
    // Returns the list of root SceneNodes to be stored in OpenGLApp::nodes.
    static std::vector<SceneNode*> Build(GeometryManager* geoManager,
        TextureManager* texManager);
};

#endif