#include <scene_builder.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <string>

std::vector<SceneNode*> SceneBuilder::Build(GeometryManager* geoManager, TextureManager* texManager) {
    std::vector<SceneNode*> allNodes;

    geoManager->CreatePlane("plane");
    geoManager->CreateSphere("sphere");
    geoManager->CreateCylinder("cylinder");
    geoManager->CreateCone("cone");

    Geometry* planeGeo = geoManager->GetGeometry("plane");
    Geometry* sphereGeo = geoManager->GetGeometry("sphere");
    Geometry* cylinderGeo = geoManager->GetGeometry("cylinder");
    Geometry* coneGeo = geoManager->GetGeometry("cone");

    GLuint grassTex = texManager->LoadTexture("grass", "textures/grass.png");
    GLuint barkTex = texManager->LoadTexture("bark", "textures/bark.png");
    GLuint stoneTex = texManager->LoadTexture("stone", "textures/stone.png");
    GLuint leavesTex = texManager->LoadTexture("leaves", "textures/leaves.png");

    // -----------------------------------------------
    // GROUND
    // -----------------------------------------------
    SceneNode* ground = new SceneNode("ground");
    ground->SetGeometry(planeGeo);
    ground->SetScale(glm::vec3(200.0f, 1.0f, 200.0f));
    ground->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    ground->SetTexture(grassTex);
    allNodes.push_back(ground);

    // -----------------------------------------------
    // CAMPFIRE ROCKS - slightly expanded (radius 2.2)
    // -----------------------------------------------
    const float pi = 3.14159f;
    const float rockRadius = 2.2f;
    const int   numRocks = 12;

    float rockScalesX[] = { 0.75f, 0.9f, 0.7f, 0.95f, 0.8f, 0.85f, 0.75f, 0.95f, 0.65f, 0.9f, 0.8f, 0.75f };
    float rockScalesY[] = { 0.5f, 0.55f, 0.45f, 0.6f, 0.5f, 0.55f, 0.45f, 0.55f, 0.5f, 0.6f, 0.45f, 0.55f };
    float rockScalesZ[] = { 0.85f, 0.75f, 0.95f, 0.7f, 0.9f, 0.8f, 0.95f, 0.75f, 0.85f, 0.7f, 0.95f, 0.8f };

    for (int i = 0; i < numRocks; i++) {
        float angle = (float)i * (2.0f * pi / (float)numRocks);
        float rx = rockRadius * cosf(angle);
        float rz = rockRadius * sinf(angle);

        SceneNode* rock = new SceneNode("rock" + std::to_string(i));
        rock->SetGeometry(sphereGeo);
        rock->SetTranslation(glm::vec3(rx, 0.15f, rz));
        rock->SetScale(glm::vec3(rockScalesX[i], rockScalesY[i], rockScalesZ[i]));
        rock->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
        rock->SetTexture(stoneTex);
        allNodes.push_back(rock);
    }

    // -----------------------------------------------
    // CAMPFIRE LOGS - slightly bigger
    // -----------------------------------------------
    SceneNode* log1 = new SceneNode("log1");
    log1->SetGeometry(cylinderGeo);
    log1->SetTranslation(glm::vec3(0.0f, 0.2f, 0.0f));
    log1->SetScale(glm::vec3(0.26f, 4.0f, 0.26f));
    log1->SetRotation(90.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    log1->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    log1->SetTexture(barkTex);
    allNodes.push_back(log1);

    SceneNode* log2 = new SceneNode("log2");
    log2->SetGeometry(cylinderGeo);
    log2->SetTranslation(glm::vec3(0.0f, 0.2f, 0.0f));
    log2->SetScale(glm::vec3(0.26f, 4.0f, 0.26f));
    log2->SetRotation(90.0f, glm::vec3(-0.866f, 0.0f, 0.5f));
    log2->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    log2->SetTexture(barkTex);
    allNodes.push_back(log2);

    SceneNode* log3 = new SceneNode("log3");
    log3->SetGeometry(cylinderGeo);
    log3->SetTranslation(glm::vec3(0.0f, 0.2f, 0.0f));
    log3->SetScale(glm::vec3(0.26f, 4.0f, 0.26f));
    log3->SetRotation(90.0f, glm::vec3(-0.866f, 0.0f, -0.5f));
    log3->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    log3->SetTexture(barkTex);
    allNodes.push_back(log3);

    // -----------------------------------------------
    // STUMPS near fire
    // -----------------------------------------------
    SceneNode* stump1 = new SceneNode("stump1");
    stump1->SetGeometry(cylinderGeo);
    stump1->SetTranslation(glm::vec3(4.0f, 0.2f, 1.5f));
    stump1->SetScale(glm::vec3(0.5f, 0.4f, 0.5f));
    stump1->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    stump1->SetTexture(barkTex);
    allNodes.push_back(stump1);

    SceneNode* stump2 = new SceneNode("stump2");
    stump2->SetGeometry(cylinderGeo);
    stump2->SetTranslation(glm::vec3(-3.5f, 0.2f, 2.5f));
    stump2->SetScale(glm::vec3(0.6f, 0.35f, 0.6f));
    stump2->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    stump2->SetTexture(barkTex);
    allNodes.push_back(stump2);

    SceneNode* stump3 = new SceneNode("stump3");
    stump3->SetGeometry(cylinderGeo);
    stump3->SetTranslation(glm::vec3(0.5f, 0.2f, -4.5f));
    stump3->SetScale(glm::vec3(0.55f, 0.3f, 0.55f));
    stump3->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    stump3->SetTexture(barkTex);
    allNodes.push_back(stump3);

    // -----------------------------------------------
    // LOG BENCH beside fire
    // -----------------------------------------------
    SceneNode* bench = new SceneNode("bench");
    bench->SetGeometry(cylinderGeo);
    bench->SetTranslation(glm::vec3(5.5f, 0.3f, 0.0f));
    bench->SetScale(glm::vec3(0.35f, 3.5f, 0.35f));
    bench->SetRotation(90.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    bench->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    bench->SetTexture(barkTex);
    allNodes.push_back(bench);

    // -----------------------------------------------
    // TREES - 3 rings (inner, middle, outer)
    // -----------------------------------------------
    struct TreeDef { float x, z, scale; int type; };
    TreeDef trees[] = {
        // Inner ring (~10-11 units)
        { -5.0f,  10.0f, 1.0f, 0 },
        {  0.0f,  11.0f, 1.2f, 0 },
        {  5.0f,  10.0f, 0.9f, 0 },
        { -6.0f, -10.0f, 1.1f, 1 },
        {  0.0f, -12.0f, 1.3f, 0 },
        {  6.0f, -10.0f, 1.0f, 1 },
        { -11.0f,  4.0f, 1.2f, 0 },
        { -11.0f, -3.0f, 0.9f, 1 },
        { -10.0f,  0.0f, 1.1f, 0 },
        {  11.0f,  4.0f, 1.0f, 0 },
        {  11.0f, -3.0f, 1.2f, 1 },
        {  10.0f,  0.0f, 0.9f, 0 },

        // Middle ring (~20 units)
        { -8.0f,  19.0f, 0.85f, 0 },
        {  8.0f,  19.0f, 0.9f,  1 },
        {  0.0f,  21.0f, 0.95f, 0 },
        {  19.0f,  8.0f, 0.8f,  0 },
        {  20.0f, -6.0f, 0.9f,  1 },
        {  8.0f, -19.0f, 0.85f, 0 },
        { -8.0f, -20.0f, 0.8f,  1 },
        { -19.0f, -7.0f, 0.9f,  0 },
        { -20.0f,  6.0f, 0.85f, 1 },
        {  0.0f,  -21.0f, 0.9f, 0 },

        // Outer ring (~32 units)
        { -10.0f,  31.0f, 0.7f,  0 },
        {  10.0f,  30.0f, 0.65f, 0 },
        {  0.0f,   33.0f, 0.7f,  0 },
        {  30.0f,  12.0f, 0.7f,  1 },
        {  32.0f,  -8.0f, 0.65f, 0 },
        {  12.0f, -30.0f, 0.7f,  0 },
        { -10.0f, -32.0f, 0.65f, 1 },
        { -30.0f, -10.0f, 0.7f,  0 },
        { -32.0f,   8.0f, 0.65f, 0 },
        {   0.0f, -33.0f, 0.7f,  0 },
    };
    int numTrees = 32;

    for (int i = 0; i < numTrees; i++) {
        float tx = trees[i].x;
        float tz = trees[i].z;
        float s = trees[i].scale;
        float trunkTop = 3.0f * s;

        SceneNode* trunk = new SceneNode("trunk" + std::to_string(i));
        trunk->SetGeometry(cylinderGeo);
        trunk->SetTranslation(glm::vec3(tx, 1.5f * s, tz));
        trunk->SetScale(glm::vec3(0.4f * s, 3.0f * s, 0.4f * s));
        trunk->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
        trunk->SetTexture(barkTex);
        allNodes.push_back(trunk);

        if (trees[i].type == 0) {
            SceneNode* c1 = new SceneNode("cone1_" + std::to_string(i));
            c1->SetGeometry(coneGeo);
            c1->SetTranslation(glm::vec3(tx, trunkTop + 1.0f * s, tz));
            c1->SetScale(glm::vec3(2.2f * s, 2.5f * s, 2.2f * s));
            c1->SetColor(glm::vec3(0.28f, 0.58f, 0.28f));
            c1->SetTexture(leavesTex);
            allNodes.push_back(c1);

            SceneNode* c2 = new SceneNode("cone2_" + std::to_string(i));
            c2->SetGeometry(coneGeo);
            c2->SetTranslation(glm::vec3(tx, trunkTop + 2.6f * s, tz));
            c2->SetScale(glm::vec3(1.7f * s, 2.5f * s, 1.7f * s));
            c2->SetColor(glm::vec3(0.33f, 0.63f, 0.33f));
            c2->SetTexture(leavesTex);
            allNodes.push_back(c2);

            SceneNode* c3 = new SceneNode("cone3_" + std::to_string(i));
            c3->SetGeometry(coneGeo);
            c3->SetTranslation(glm::vec3(tx, trunkTop + 4.0f * s, tz));
            c3->SetScale(glm::vec3(1.1f * s, 2.0f * s, 1.1f * s));
            c3->SetColor(glm::vec3(0.38f, 0.68f, 0.38f));
            c3->SetTexture(leavesTex);
            allNodes.push_back(c3);
        }
        else {
            SceneNode* foliage = new SceneNode("foliage_" + std::to_string(i));
            foliage->SetGeometry(sphereGeo);
            foliage->SetTranslation(glm::vec3(tx, trunkTop + 1.0f * s, tz));
            foliage->SetScale(glm::vec3(2.2f * s, 2.0f * s, 2.2f * s));
            foliage->SetColor(glm::vec3(0.28f, 0.58f, 0.28f));
            foliage->SetTexture(leavesTex);
            allNodes.push_back(foliage);
        }
    }

    // -----------------------------------------------
    // BUSHES scattered between rings
    // -----------------------------------------------
    struct BushDef { float x, z, sx, sz; };
    BushDef bushes[] = {
        {  13.0f,  7.0f,  1.8f, 1.5f },
        { -14.0f,  5.0f,  2.0f, 1.6f },
        {   7.0f, 15.0f,  1.5f, 1.8f },
        {  -7.0f,-14.0f,  1.7f, 1.4f },
        {  15.0f, -7.0f,  1.6f, 1.9f },
        { -13.0f, -6.0f,  1.9f, 1.5f },
        {   5.0f, 17.0f,  1.4f, 1.6f },
        { -15.0f,  3.0f,  1.8f, 1.7f },
    };
    int numBushes = 8;

    for (int i = 0; i < numBushes; i++) {
        SceneNode* bush = new SceneNode("bush" + std::to_string(i));
        bush->SetGeometry(sphereGeo);
        bush->SetTranslation(glm::vec3(bushes[i].x, 0.4f, bushes[i].z));
        bush->SetScale(glm::vec3(bushes[i].sx, 0.55f, bushes[i].sz));
        bush->SetColor(glm::vec3(0.1f, 0.3f, 0.1f));
        bush->SetTexture(leavesTex);
        allNodes.push_back(bush);
    }

    // -----------------------------------------------
    // DISTANT MOUNTAINS on the horizon
    // -----------------------------------------------
    struct MtnDef { float x, z, sx, sy, sz; };
    MtnDef mountains[] = {
        {   0.0f, -70.0f, 18.0f, 30.0f, 18.0f },
        { -45.0f, -55.0f, 14.0f, 24.0f, 14.0f },
        {  45.0f, -55.0f, 14.0f, 22.0f, 14.0f },
        { -65.0f,   0.0f, 12.0f, 20.0f, 12.0f },
        {  65.0f,   0.0f, 12.0f, 20.0f, 12.0f },
    };
    int numMountains = 5;

    for (int i = 0; i < numMountains; i++) {
        SceneNode* mtn = new SceneNode("mountain" + std::to_string(i));
        mtn->SetGeometry(coneGeo);
        mtn->SetTranslation(glm::vec3(mountains[i].x, 0.0f, mountains[i].z));
        mtn->SetScale(glm::vec3(mountains[i].sx, mountains[i].sy, mountains[i].sz));
        mtn->SetColor(glm::vec3(0.15f, 0.15f, 0.2f));
        mtn->SetTexture(stoneTex);
        allNodes.push_back(mtn);
    }

    return allNodes;
}