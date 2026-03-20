
#include <scene_builder.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <string>

std::vector<SceneNode*> SceneBuilder::Build(GeometryManager* geoManager, TextureManager* texManager) {
    std::vector<SceneNode*> allNodes;

    // -----------------------------------------------
    // Create geometry primitives
    // -----------------------------------------------
    geoManager->CreatePlane("plane");
    geoManager->CreateSphere("sphere");
    geoManager->CreateCylinder("cylinder");
    geoManager->CreateCone("cone");

    Geometry* planeGeo = geoManager->GetGeometry("plane");
    Geometry* sphereGeo = geoManager->GetGeometry("sphere");
    Geometry* cylinderGeo = geoManager->GetGeometry("cylinder");
    Geometry* coneGeo = geoManager->GetGeometry("cone");

    // -----------------------------------------------
    // Load textures (paths relative to exe location)
    // -----------------------------------------------
    GLuint grassTex = texManager->LoadTexture("grass", "textures/grass.png");
    GLuint barkTex = texManager->LoadTexture("bark", "textures/bark.png");
    GLuint stoneTex = texManager->LoadTexture("stone", "textures/stone.png");
    GLuint leavesTex = texManager->LoadTexture("leaves", "textures/leaves.png");

    // -----------------------------------------------
    // GROUND
    // -----------------------------------------------
    SceneNode* ground = new SceneNode("ground");
    ground->SetGeometry(planeGeo);
    ground->SetScale(glm::vec3(40.0f, 1.0f, 40.0f));
    ground->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));   // white = texture shows through
    ground->SetTexture(grassTex);
    allNodes.push_back(ground);

    // -----------------------------------------------
    // CAMPFIRE ROCKS (6 rocks in a circle)
    // -----------------------------------------------
    const float pi = 3.14159f;
    const float rockRadius = 1.8f;
    const int   numRocks = 6;

    for (int i = 0; i < numRocks; i++) {
        float angle = (float)i * (2.0f * pi / (float)numRocks);
        float rx = rockRadius * cosf(angle);
        float rz = rockRadius * sinf(angle);

        SceneNode* rock = new SceneNode("rock" + std::to_string(i));
        rock->SetGeometry(sphereGeo);
        rock->SetTranslation(glm::vec3(rx, 0.2f, rz));
        rock->SetScale(glm::vec3(0.75f, 0.5f, 0.75f));
        rock->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
        rock->SetTexture(stoneTex);
        allNodes.push_back(rock);
    }

    // -----------------------------------------------
    // CAMPFIRE LOGS (3 cylinders crossing at center)
    // -----------------------------------------------

    // Log 1: along X axis
    SceneNode* log1 = new SceneNode("log1");
    log1->SetGeometry(cylinderGeo);
    log1->SetTranslation(glm::vec3(0.0f, 0.18f, 0.0f));
    log1->SetScale(glm::vec3(0.22f, 3.2f, 0.22f));
    log1->SetRotation(90.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    log1->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    log1->SetTexture(barkTex);
    allNodes.push_back(log1);

    // Log 2: at 60 deg in XZ plane
    SceneNode* log2 = new SceneNode("log2");
    log2->SetGeometry(cylinderGeo);
    log2->SetTranslation(glm::vec3(0.0f, 0.18f, 0.0f));
    log2->SetScale(glm::vec3(0.22f, 3.2f, 0.22f));
    log2->SetRotation(90.0f, glm::vec3(-0.866f, 0.0f, 0.5f));
    log2->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    log2->SetTexture(barkTex);
    allNodes.push_back(log2);

    // Log 3: at 120 deg in XZ plane
    SceneNode* log3 = new SceneNode("log3");
    log3->SetGeometry(cylinderGeo);
    log3->SetTranslation(glm::vec3(0.0f, 0.18f, 0.0f));
    log3->SetScale(glm::vec3(0.22f, 3.2f, 0.22f));
    log3->SetRotation(90.0f, glm::vec3(-0.866f, 0.0f, -0.5f));
    log3->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    log3->SetTexture(barkTex);
    allNodes.push_back(log3);

    // -----------------------------------------------
    // TREES (trunk + cone foliage, 4 trees)
    // -----------------------------------------------
    struct TreeDef { float x, z, scale; };
    TreeDef trees[] = {
        { -8.0f,  6.0f, 1.0f },
        {  9.0f,  7.5f, 1.3f },
        {  6.5f, -9.0f, 0.9f },
        { -7.0f, -8.0f, 1.1f }
    };
    int numTrees = 4;

    for (int i = 0; i < numTrees; i++) {
        float tx = trees[i].x;
        float tz = trees[i].z;
        float s = trees[i].scale;

        // Trunk
        SceneNode* trunk = new SceneNode("trunk" + std::to_string(i));
        trunk->SetGeometry(cylinderGeo);
        trunk->SetTranslation(glm::vec3(tx, 1.5f * s, tz));
        trunk->SetScale(glm::vec3(0.4f * s, 3.0f * s, 0.4f * s));
        trunk->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
        trunk->SetTexture(barkTex);
        allNodes.push_back(trunk);

        // Foliage cone
        float trunkTop = 1.5f * s + (3.0f * s * 0.5f);
        SceneNode* top = new SceneNode("treetop" + std::to_string(i));
        top->SetGeometry(coneGeo);
        top->SetTranslation(glm::vec3(tx, trunkTop + 1.5f * s, tz));
        top->SetScale(glm::vec3(1.8f * s, 3.0f * s, 1.8f * s));
        top->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
        top->SetTexture(leavesTex);
        allNodes.push_back(top);
    }

    return allNodes;
}