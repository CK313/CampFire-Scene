#include <geometry_manager.h>
#include <cmath>

Geometry* GeometryManager::GetGeometry(std::string name) {
    for (std::vector<Geometry*>::iterator it = geometryList_.begin(); it != geometryList_.end(); ++it) {
        if ((*it)->GetName().compare(name) == 0) {
            return (*it);
        }
    }
    return NULL;
}

void GeometryManager::CreateCube(std::string name) {
    Geometry* geometry = new Geometry(name);
    geometry->AddSegment(GL_QUADS);

    // Each face: 4 vertices with correct normal and UV coords

    // Top face (normal: +Y)
    {
        Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(0.5f, 0.5f, -0.5f); v1->normal_ = glm::vec3(0, 1, 0); v1->texCoord_ = glm::vec2(1, 1); v1->color_ =
            glm::vec3(0, 1, 0);
        Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(-0.5f, 0.5f, -0.5f); v2->normal_ = glm::vec3(0, 1, 0); v2->texCoord_ = glm::vec2(0, 1); v2->color_ =
            glm::vec3(0, 1, 0);
        Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(-0.5f, 0.5f, 0.5f); v3->normal_ = glm::vec3(0, 1, 0); v3->texCoord_ = glm::vec2(0, 0); v3->color_ =
            glm::vec3(0, 1, 0);
        Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(0.5f, 0.5f, 0.5f); v4->normal_ = glm::vec3(0, 1, 0); v4->texCoord_ = glm::vec2(1, 0); v4->color_ =
            glm::vec3(0, 1, 0);
        geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    }
    // Bottom face (normal: -Y)
    {
        Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(0.5f, -0.5f, 0.5f); v1->normal_ = glm::vec3(0, -1, 0); v1->texCoord_ = glm::vec2(1, 0); v1->color_ =
            glm::vec3(1, 0.5f, 0);
        Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(-0.5f, -0.5f, 0.5f); v2->normal_ = glm::vec3(0, -1, 0); v2->texCoord_ = glm::vec2(0, 0); v2->color_ =
            glm::vec3(1, 0.5f, 0);
        Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(-0.5f, -0.5f, -0.5f); v3->normal_ = glm::vec3(0, -1, 0); v3->texCoord_ = glm::vec2(0, 1); v3->color_ =
            glm::vec3(1, 0.5f, 0);
        Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(0.5f, -0.5f, -0.5f); v4->normal_ = glm::vec3(0, -1, 0); v4->texCoord_ = glm::vec2(1, 1); v4->color_ =
            glm::vec3(1, 0.5f, 0);
        geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    }
    // Front face (normal: +Z)
    {
        Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(0.5f, 0.5f, 0.5f); v1->normal_ = glm::vec3(0, 0, 1); v1->texCoord_ = glm::vec2(1, 1); v1->color_ =
            glm::vec3(1, 0, 0);
        Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(-0.5f, 0.5f, 0.5f); v2->normal_ = glm::vec3(0, 0, 1); v2->texCoord_ = glm::vec2(0, 1); v2->color_ =
            glm::vec3(1, 0, 0);
        Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(-0.5f, -0.5f, 0.5f); v3->normal_ = glm::vec3(0, 0, 1); v3->texCoord_ = glm::vec2(0, 0); v3->color_ =
            glm::vec3(1, 0, 0);
        Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(0.5f, -0.5f, 0.5f); v4->normal_ = glm::vec3(0, 0, 1); v4->texCoord_ = glm::vec2(1, 0); v4->color_ =
            glm::vec3(1, 0, 0);
        geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    }
    // Back face (normal: -Z)
    {
        Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(0.5f, -0.5f, -0.5f); v1->normal_ = glm::vec3(0, 0, -1); v1->texCoord_ = glm::vec2(0, 0); v1->color_ =
            glm::vec3(1, 1, 0);
        Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(-0.5f, -0.5f, -0.5f); v2->normal_ = glm::vec3(0, 0, -1); v2->texCoord_ = glm::vec2(1, 0); v2->color_ =
            glm::vec3(1, 1, 0);
        Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(-0.5f, 0.5f, -0.5f); v3->normal_ = glm::vec3(0, 0, -1); v3->texCoord_ = glm::vec2(1, 1); v3->color_ =
            glm::vec3(1, 1, 0);
        Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(0.5f, 0.5f, -0.5f); v4->normal_ = glm::vec3(0, 0, -1); v4->texCoord_ = glm::vec2(0, 1); v4->color_ =
            glm::vec3(1, 1, 0);
        geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    }
    // Left face (normal: -X)
    {
        Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(-0.5f, 0.5f, 0.5f); v1->normal_ = glm::vec3(-1, 0, 0); v1->texCoord_ = glm::vec2(1, 1); v1->color_ =
            glm::vec3(0, 0, 1);
        Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(-0.5f, 0.5f, -0.5f); v2->normal_ = glm::vec3(-1, 0, 0); v2->texCoord_ = glm::vec2(0, 1); v2->color_ =
            glm::vec3(0, 0, 1);
        Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(-0.5f, -0.5f, -0.5f); v3->normal_ = glm::vec3(-1, 0, 0); v3->texCoord_ = glm::vec2(0, 0); v3->color_ =
            glm::vec3(0, 0, 1);
        Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(-0.5f, -0.5f, 0.5f); v4->normal_ = glm::vec3(-1, 0, 0); v4->texCoord_ = glm::vec2(1, 0); v4->color_ =
            glm::vec3(0, 0, 1);
        geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    }
    // Right face (normal: +X)
    {
        Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(0.5f, 0.5f, -0.5f); v1->normal_ = glm::vec3(1, 0, 0); v1->texCoord_ = glm::vec2(1, 1); v1->color_ =
            glm::vec3(1, 0, 1);
        Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(0.5f, 0.5f, 0.5f); v2->normal_ = glm::vec3(1, 0, 0); v2->texCoord_ = glm::vec2(0, 1); v2->color_ =
            glm::vec3(1, 0, 1);
        Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(0.5f, -0.5f, 0.5f); v3->normal_ = glm::vec3(1, 0, 0); v3->texCoord_ = glm::vec2(0, 0); v3->color_ =
            glm::vec3(1, 0, 1);
        Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(0.5f, -0.5f, -0.5f); v4->normal_ = glm::vec3(1, 0, 0); v4->texCoord_ = glm::vec2(1, 0); v4->color_ =
            glm::vec3(1, 0, 1);
        geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    }

    geometryList_.push_back(geometry);
}

void GeometryManager::CreateCylinder(std::string name) {
    Geometry* geometry = new Geometry(name);

    const float pi = 3.14159f;
    const float radius = 0.5f;
    const float height = 1.0f;
    const float step = 0.1f;

    // --- Side surface (GL_QUAD_STRIP) ---
    geometry->AddSegment(GL_QUAD_STRIP);
    for (float angle = 0.0f; angle <= 2.0f * pi + step; angle += step) {
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        float u = angle / (2.0f * pi);
        glm::vec3 sideNormal = glm::normalize(glm::vec3(x, 0.0f, z));

        Vertex* vTop = new Vertex();
        vTop->pos_ = glm::vec3(x, height / 2.0f, z);
        vTop->normal_ = sideNormal;
        vTop->texCoord_ = glm::vec2(u, 1.0f);
        vTop->color_ = glm::vec3(0.6f, 0.3f, 0.1f);

        Vertex* vBot = new Vertex();
        vBot->pos_ = glm::vec3(x, -height / 2.0f, z);
        vBot->normal_ = sideNormal;
        vBot->texCoord_ = glm::vec2(u, 0.0f);
        vBot->color_ = glm::vec3(0.6f, 0.3f, 0.1f);

        geometry->AddVertex(vTop, 0);
        geometry->AddVertex(vBot, 0);
    }

    // --- Top cap (GL_POLYGON, segment 1) ---
    geometry->AddSegment(GL_POLYGON);
    for (float angle = 0.0f; angle < 2.0f * pi; angle += step) {
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        Vertex* v = new Vertex();
        v->pos_ = glm::vec3(x, height / 2.0f, z);
        v->normal_ = glm::vec3(0.0f, 1.0f, 0.0f);
        v->texCoord_ = glm::vec2(x / radius * 0.5f + 0.5f, z / radius * 0.5f + 0.5f);
        v->color_ = glm::vec3(0.6f, 0.3f, 0.1f);
        geometry->AddVertex(v, 1);
    }

    // --- Bottom cap (GL_POLYGON, segment 2) ---
    geometry->AddSegment(GL_POLYGON);
    for (float angle = 2.0f * pi; angle > 0.0f; angle -= step) {
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        Vertex* v = new Vertex();
        v->pos_ = glm::vec3(x, -height / 2.0f, z);
        v->normal_ = glm::vec3(0.0f, -1.0f, 0.0f);
        v->texCoord_ = glm::vec2(x / radius * 0.5f + 0.5f, z / radius * 0.5f + 0.5f);
        v->color_ = glm::vec3(0.6f, 0.3f, 0.1f);
        geometry->AddVertex(v, 2);
    }

    geometryList_.push_back(geometry);
}

void GeometryManager::CreateSphere(std::string name) {
    Geometry* geometry = new Geometry(name);

    const float pi = 3.14159f;
    const float radius = 0.5f;
    const int lats = 15;
    const int longs = 15;

    for (int i = 0; i <= lats; i++) {
        double lat0 = pi * (-0.5 + (double)(i - 1) / lats);
        double z0 = sin(lat0);
        double zr0 = cos(lat0);

        double lat1 = pi * (-0.5 + (double)i / lats);
        double z1 = sin(lat1);
        double zr1 = cos(lat1);

        geometry->AddSegment(GL_QUAD_STRIP);
        for (int j = 0; j <= longs; j++) {
            double lng = 2.0 * pi * (double)(j - 1) / longs;
            double x = cos(lng);
            double y = sin(lng);

            float u = (float)j / (float)longs;
            float v0 = (float)(i - 1) / (float)lats;
            float v1 = (float)i / (float)lats;

            glm::vec3 color = glm::vec3(0.2f, 0.6f, 0.2f);

            Vertex* vert1 = new Vertex();
            vert1->pos_ = glm::vec3(radius * x * zr0, radius * y * zr0, radius * z0);
            vert1->normal_ = glm::normalize(glm::vec3(x * zr0, y * zr0, z0));
            vert1->texCoord_ = glm::vec2(u, v0);
            vert1->color_ = color;

            Vertex* vert2 = new Vertex();
            vert2->pos_ = glm::vec3(radius * x * zr1, radius * y * zr1, radius * z1);
            vert2->normal_ = glm::normalize(glm::vec3(x * zr1, y * zr1, z1));
            vert2->texCoord_ = glm::vec2(u, v1);
            vert2->color_ = color;

            geometry->AddVertex(vert1, i);
            geometry->AddVertex(vert2, i);
        }
    }

    geometryList_.push_back(geometry);
}

void GeometryManager::CreateCone(std::string name) {
    Geometry* geometry = new Geometry(name);

    const float pi = 3.14159f;
    const float radius = 0.5f;
    const float height = 1.0f;
    const float step = 0.1f;

    // Slant length for normal calculation
    float slant = sqrt(radius * radius + height * height);
    float ny = radius / slant;   // y component of side normal
    float nr = height / slant;   // radial scale of side normal

    // --- Side surface (GL_TRIANGLES) ---
    // Each step creates a triangle: tip + two base points
    geometry->AddSegment(GL_TRIANGLES);
    for (float angle = 0.0f; angle < 2.0f * pi; angle += step) {
        float x0 = radius * cos(angle);
        float z0 = radius * sin(angle);
        float x1 = radius * cos(angle + step);
        float z1 = radius * sin(angle + step);

        float u0 = angle / (2.0f * pi);
        float u1 = (angle + step) / (2.0f * pi);

        glm::vec3 n0 = glm::normalize(glm::vec3(cos(angle) * nr, ny, sin(angle) * nr));
        glm::vec3 n1 = glm::normalize(glm::vec3(cos(angle + step) * nr, ny, sin(angle + step) * nr));
        glm::vec3 nTip = glm::normalize(glm::vec3(cos(angle + step * 0.5f) * nr, ny, sin(angle + step * 0.5f) * nr));

        // Tip vertex
        Vertex* vTip = new Vertex();
        vTip->pos_ = glm::vec3(0.0f, height / 2.0f, 0.0f);
        vTip->normal_ = nTip;
        vTip->texCoord_ = glm::vec2((u0 + u1) * 0.5f, 1.0f);
        vTip->color_ = glm::vec3(0.1f, 0.4f, 0.1f);

        // Base vertex 0
        Vertex* vBase0 = new Vertex();
        vBase0->pos_ = glm::vec3(x0, -height / 2.0f, z0);
        vBase0->normal_ = n0;
        vBase0->texCoord_ = glm::vec2(u0, 0.0f);
        vBase0->color_ = glm::vec3(0.1f, 0.4f, 0.1f);

        // Base vertex 1
        Vertex* vBase1 = new Vertex();
        vBase1->pos_ = glm::vec3(x1, -height / 2.0f, z1);
        vBase1->normal_ = n1;
        vBase1->texCoord_ = glm::vec2(u1, 0.0f);
        vBase1->color_ = glm::vec3(0.1f, 0.4f, 0.1f);

        geometry->AddVertex(vBase0, 0);
        geometry->AddVertex(vBase1, 0);
        geometry->AddVertex(vTip, 0);
    }

    // --- Bottom cap (GL_POLYGON, segment 1) ---
    geometry->AddSegment(GL_POLYGON);
    for (float angle = 2.0f * pi; angle > 0.0f; angle -= step) {
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        Vertex* v = new Vertex();
        v->pos_ = glm::vec3(x, -height / 2.0f, z);
        v->normal_ = glm::vec3(0.0f, -1.0f, 0.0f);
        v->texCoord_ = glm::vec2(x / radius * 0.5f + 0.5f, z / radius * 0.5f + 0.5f);
        v->color_ = glm::vec3(0.1f, 0.4f, 0.1f);
        geometry->AddVertex(v, 1);
    }

    geometryList_.push_back(geometry);
}

void GeometryManager::CreatePlane(std::string name) {
    // A flat horizontal quad centered at origin, 1x1 in XZ, Y=0
    // Scale it via SceneNode::SetScale to make it the ground size
    Geometry* geometry = new Geometry(name);
    geometry->AddSegment(GL_QUADS);

    float h = 0.5f;  // half-size = 0.5, so full size = 1.0 (scale in scene)

    Vertex* v1 = new Vertex();
    v1->pos_ = glm::vec3(-h, 0.0f, h);
    v1->normal_ = glm::vec3(0.0f, 1.0f, 0.0f);
    v1->texCoord_ = glm::vec2(0.0f, 0.0f);
    v1->color_ = glm::vec3(0.3f, 0.5f, 0.2f);

    Vertex* v2 = new Vertex();
    v2->pos_ = glm::vec3(h, 0.0f, h);
    v2->normal_ = glm::vec3(0.0f, 1.0f, 0.0f);
    v2->texCoord_ = glm::vec2(1.0f, 0.0f);
    v2->color_ = glm::vec3(0.3f, 0.5f, 0.2f);

    Vertex* v3 = new Vertex();
    v3->pos_ = glm::vec3(h, 0.0f, -h);
    v3->normal_ = glm::vec3(0.0f, 1.0f, 0.0f);
    v3->texCoord_ = glm::vec2(1.0f, 1.0f);
    v3->color_ = glm::vec3(0.3f, 0.5f, 0.2f);

    Vertex* v4 = new Vertex();
    v4->pos_ = glm::vec3(-h, 0.0f, -h);
    v4->normal_ = glm::vec3(0.0f, 1.0f, 0.0f);
    v4->texCoord_ = glm::vec2(0.0f, 1.0f);
    v4->color_ = glm::vec3(0.3f, 0.5f, 0.2f);

    geometry->AddVertex(v1);
    geometry->AddVertex(v2);
    geometry->AddVertex(v3);
    geometry->AddVertex(v4);

    geometryList_.push_back(geometry);
}

void GeometryManager::CreateTriangle(std::string name) {
    Geometry* geometry = new Geometry(name);
    geometry->AddSegment(GL_TRIANGLES);

    Vertex* v1 = new Vertex();
    v1->pos_ = glm::vec3(-0.5f, -0.5f, 0.0f);
    v1->normal_ = glm::vec3(0.0f, 0.0f, 1.0f);
    v1->texCoord_ = glm::vec2(0.0f, 0.0f);
    v1->color_ = glm::vec3(0, 1, 0);

    Vertex* v2 = new Vertex();
    v2->pos_ = glm::vec3(0.5f, -0.5f, 0.0f);
    v2->normal_ = glm::vec3(0.0f, 0.0f, 1.0f);
    v2->texCoord_ = glm::vec2(1.0f, 0.0f);
    v2->color_ = glm::vec3(0, 1, 0);

    Vertex* v3 = new Vertex();
    v3->pos_ = glm::vec3(0.0f, 0.366f, 0.0f);
    v3->normal_ = glm::vec3(0.0f, 0.0f, 1.0f);
    v3->texCoord_ = glm::vec2(0.5f, 1.0f);
    v3->color_ = glm::vec3(0, 1, 0);

    geometry->AddVertex(v1);
    geometry->AddVertex(v2);
    geometry->AddVertex(v3);
    geometryList_.push_back(geometry);
}

void GeometryManager::CreateSquare(std::string name) {
    Geometry* geometry = new Geometry(name);
    geometry->AddSegment(GL_QUADS);

    Vertex* v1 = new Vertex(); v1->pos_ = glm::vec3(-0.5f, 0.0f, 0.5f); v1->normal_ = glm::vec3(0, 1, 0); v1->texCoord_ = glm::vec2(0, 0); v1->color_ =
        glm::vec3(1, 0, 0);
    Vertex* v2 = new Vertex(); v2->pos_ = glm::vec3(0.5f, 0.0f, 0.5f); v2->normal_ = glm::vec3(0, 1, 0); v2->texCoord_ = glm::vec2(1, 0); v2->color_ =
        glm::vec3(1, 0, 0);
    Vertex* v3 = new Vertex(); v3->pos_ = glm::vec3(0.5f, 0.0f, -0.5f); v3->normal_ = glm::vec3(0, 1, 0); v3->texCoord_ = glm::vec2(1, 1); v3->color_ =
        glm::vec3(1, 0, 0);
    Vertex* v4 = new Vertex(); v4->pos_ = glm::vec3(-0.5f, 0.0f, -0.5f); v4->normal_ = glm::vec3(0, 1, 0); v4->texCoord_ = glm::vec2(0, 1); v4->color_ =
        glm::vec3(1, 0, 0);

    geometry->AddVertex(v1); geometry->AddVertex(v2); geometry->AddVertex(v3); geometry->AddVertex(v4);
    geometryList_.push_back(geometry);
}
