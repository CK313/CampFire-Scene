#include <app.h>
#include <scene_builder.h>
#include <GL/freeglut.h>
#include <cmath>
#include <SOIL/SOIL.h>

static bool s_mouseWarping = false;

static GLuint MakeParticleTexture(int size) {
    std::vector<unsigned char> data(size * size * 4);
    float half = size * 0.5f;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float dx = (x - half) / half;
            float dy = (y - half) / half;
            float dist = sqrtf(dx * dx + dy * dy);
            float a = dist < 1.0f ? (1.0f - dist) * (1.0f - dist) : 0.0f;
            int   idx = (y * size + x) * 4;
            data[idx + 0] = 255;
            data[idx + 1] = 255;
            data[idx + 2] = 255;
            data[idx + 3] = (unsigned char)(a * 255);
        }
    }
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    return id;
}

static GLuint LoadFireTexture() {
    GLuint id = SOIL_load_OGL_texture(
        "textures/fire_particles.png",
        SOIL_LOAD_RGBA,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_INVERT_Y
    );
    return id;
}

int OpenGLApp::Init(int argc, char** argv) {
    instance_ = this;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    window_width_ = glutGet(GLUT_SCREEN_WIDTH);
    window_height_ = glutGet(GLUT_SCREEN_HEIGHT);
    window_id_ = glutCreateWindow("Campfire Scene");
    glutFullScreen();

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.02f, 0.02f, 0.08f, 1.0f);

    camera_ = new Camera();
    camera_->SetCamera(
        glm::vec3(0.0f, 2.0f, 12.0f),
        glm::vec3(0.0f, 1.5f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    camera_->SetPerspectiveView(70.0f, 1024.0f / 768.0f, 0.1f, 500.0f);

    manager_ = new GeometryManager();
    texManager_ = new TextureManager();
    lighting_ = new Lighting();
    lighting_->Init();

    particleTexID_ = MakeParticleTexture(64);
    fireParticleTexID_ = LoadFireTexture();
    fireParticles_ = new ParticleSystem(glm::vec3(0.0f, 0.5f, 0.0f), 300, FIRE);
    smokeParticles_ = new ParticleSystem(glm::vec3(0.0f, 2.0f, 0.0f), 150, SMOKE);
    emberParticles_ = new ParticleSystem(glm::vec3(0.0f, 0.6f, 0.0f), 150, EMBER);

    std::vector<SceneNode*> builtNodes = SceneBuilder::Build(manager_, texManager_);
    for (int i = 0; i < (int)builtNodes.size(); i++)
        nodes.push_back(builtNodes[i]);

    renderType = FILL;

    glutDisplayFunc(RenderCallback);
    glutReshapeFunc(ResizeCallback);
    glutKeyboardFunc(KeyboardInputCallback);
    glutSpecialFunc(SpecialKeyInputCallback);
    glutTimerFunc(10, TimerCallback, 0);
    glutPassiveMotionFunc(MouseMotionCallback);
    glutMouseWheelFunc(MouseWheelCallback);
    s_mouseWarping = true;
    glutWarpPointer(window_width_ / 2, window_height_ / 2);
    glutSetCursor(GLUT_CURSOR_NONE);

    std::cout << "=== Campfire Scene ===" << std::endl;
    std::cout << "WASD     - Move camera" << std::endl;
    std::cout << "Q/E      - Move up/down" << std::endl;
    std::cout << "Arrows   - Look around" << std::endl;
    std::cout << "8/9      - Wireframe / Fill" << std::endl;
    std::cout << "ESC      - Exit" << std::endl;

    glutMainLoop();
    return 0;
}

SceneNode* OpenGLApp::GetSceneNode(std::string name) {
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (nodes[i]->GetName().compare(name) == 0)
            return nodes[i];
    }
    return nullptr;
}

void OpenGLApp::PrintOpenGLStats() {}

static void RenderSky() {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_POINT_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);

    // --- Stars ---
    static bool  starsInit = false;
    static float starX[200], starY[200], starZ[200], starB[200];
    static float starSpeed[200], starPhase[200];
    static int   starSize[200];

    if (!starsInit) {
        srand(42);
        int count = 0;
        while (count < 200) {
            float x = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
            float y = ((float)rand() / RAND_MAX);
            float z = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
            float len = sqrtf(x * x + y * y + z * z);
            if (len < 0.001f || y < 0.05f) continue;
            starX[count] = (x / len) * 80.0f;
            starY[count] = (y / len) * 80.0f;
            starZ[count] = (z / len) * 80.0f;
            starB[count] = 0.6f + 0.4f * ((float)rand() / RAND_MAX);
            starSpeed[count] = 0.8f + 3.5f * ((float)rand() / RAND_MAX);
            starPhase[count] = 6.28f * ((float)rand() / RAND_MAX);
            starSize[count] = (rand() % 3 == 0) ? 2 : 1;
            count++;
        }
        starsInit = true;
    }

    float t = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;

    // Pass 1 — small stars (size 1)
    glPointSize(1.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 200; i++) {
        if (starSize[i] != 1) continue;
        float twinkle = (i < 140)
            ? 1.0f
            : 0.55f + 0.45f * sinf(t * starSpeed[i] + starPhase[i]);
        float b = starB[i] * twinkle;
        glColor3f(b, b, b * 0.9f + 0.1f);
        glVertex3f(starX[i], starY[i], starZ[i]);
    }
    glEnd();

    // Pass 2 — bright stars (size 2)
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 200; i++) {
        if (starSize[i] != 2) continue;
        float twinkle = (i < 140)
            ? 1.0f
            : 0.55f + 0.45f * sinf(t * starSpeed[i] + starPhase[i]);
        float b = starB[i] * twinkle;
        glColor3f(b, b, b * 0.9f + 0.1f);
        glVertex3f(starX[i], starY[i], starZ[i]);
    }
    glEnd();

    // --- Clouds ---
    static GLuint cloudTexID = 0;
    if (cloudTexID == 0) {
        cloudTexID = SOIL_load_OGL_texture(
            "textures/cloud.png",
            SOIL_LOAD_RGBA,
            SOIL_CREATE_NEW_ID,
            SOIL_FLAG_INVERT_Y
        );
    }

    if (cloudTexID != 0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, cloudTexID);

        struct CloudDef {
            float x, y, z, hw, hh;
            float speed;
            float r, g, b, a;
        };
        static const CloudDef clouds[] = {
            {  -5.0f, 21.0f, -40.0f, 11.5f, 3.0f, 0.8f,  0.62f, 0.68f, 0.82f, 0.88f },
            { -35.0f, 17.0f, -42.0f, 10.5f, 2.5f, 0.5f,  0.55f, 0.60f, 0.75f, 0.75f },
            {  20.0f, 23.0f, -45.0f,  8.0f, 2.0f, 1.1f,  0.58f, 0.63f, 0.78f, 0.70f },
            { -20.0f, 19.0f, -43.0f,  9.0f, 2.5f, 0.65f, 0.60f, 0.65f, 0.80f, 0.72f },
            {  10.0f, 25.0f, -47.0f,  7.0f, 2.0f, 0.9f,  0.56f, 0.62f, 0.76f, 0.68f },
        };
        const int numClouds = 5;
        const float wrapWidth = 90.0f;

        for (int i = 0; i < numClouds; i++) {
            const CloudDef& c = clouds[i];
            float offset = fmodf(t * c.speed, wrapWidth);
            float cx = c.x + offset;

            glColor4f(c.r, c.g, c.b, c.a);
            glBegin(GL_QUADS);
            glTexCoord2f(0, 0); glVertex3f(cx - c.hw, c.y - c.hh, c.z);
            glTexCoord2f(1, 0); glVertex3f(cx + c.hw, c.y - c.hh, c.z);
            glTexCoord2f(1, 1); glVertex3f(cx + c.hw, c.y + c.hh, c.z);
            glTexCoord2f(0, 1); glVertex3f(cx - c.hw, c.y + c.hh, c.z);
            glEnd();
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_BLEND);
        glDisable(GL_TEXTURE_2D);
    }

    // --- Moon ---
    static GLuint moonGlowTexID = 0;
    if (moonGlowTexID == 0) {
        const int sz = 128;
        std::vector<unsigned char> gd(sz * sz * 4);
        float half = sz * 0.5f;
        for (int y = 0; y < sz; y++) {
            for (int x = 0; x < sz; x++) {
                float dx = (x - half) / half;
                float dy = (y - half) / half;
                float d = sqrtf(dx * dx + dy * dy);
                float a = d < 1.0f ? (1.0f - d * d) * (1.0f - d * d) : 0.0f;
                int   i = (y * sz + x) * 4;
                gd[i + 0] = 255; gd[i + 1] = 255; gd[i + 2] = 220;
                gd[i + 3] = (unsigned char)(a * 150.0f);
            }
        }
        glGenTextures(1, &moonGlowTexID);
        glBindTexture(GL_TEXTURE_2D, moonGlowTexID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sz, sz, 0, GL_RGBA, GL_UNSIGNED_BYTE, gd.data());
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    static GLuint moonTexID = 0;
    if (moonTexID == 0) {
        int w, h, ch;
        unsigned char* raw = SOIL_load_image("textures/moon_texture.png", &w, &h, &ch, SOIL_LOAD_RGB);
        if (raw) {
            std::vector<unsigned char> bright(w * h * 3);
            for (int i = 0; i < w * h * 3; i++) {
                float v = raw[i] / 255.0f;
                v = 0.50f + v * 0.50f;
                bright[i] = (unsigned char)(v * 255.0f);
            }
            SOIL_free_image_data(raw);
            glGenTextures(1, &moonTexID);
            glBindTexture(GL_TEXTURE_2D, moonTexID);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, bright.data());
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glBindTexture(GL_TEXTURE_2D, 0);
        }
    }

    float mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);
    glm::vec3 camRight(mv[0], mv[4], mv[8]);
    glm::vec3 camUp(mv[1], mv[5], mv[9]);
    glm::vec3 moonPos(-22.0f, 30.0f, -60.0f);

    // 1. Moon sphere (FIRST)
    glEnable(GL_LIGHTING);
    if (moonTexID != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, moonTexID);
    }
    GLfloat moonEmit[] = { 0.95f, 0.95f, 0.85f, 1.0f };
    GLfloat noEmit[] = { 0.0f,  0.0f,  0.0f,  1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, moonEmit);
    glColor3f(1.0f, 1.0f, 0.9f);
    glPushMatrix();
    glTranslatef(moonPos.x, moonPos.y, moonPos.z);
    glutSolidSphere(2.8f, 32, 32);
    glPopMatrix();
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);

    // 2. Shadow sphere carves crescent (SECOND)
    glColor3f(0.02f, 0.02f, 0.08f);
    glPushMatrix();
    glTranslatef(-24.8f, 31.2f, -58.2f);
    glutSolidSphere(2.7f, 32, 32);
    glPopMatrix();

    // 3. Glow billboard (LAST)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, moonGlowTexID);
    glColor4f(1.0f, 1.0f, 0.88f, 0.75f);
    float hw = 6.0f;
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f((moonPos - camRight * hw - camUp * hw).x, (moonPos - camRight * hw - camUp * hw).y, (moonPos - camRight * hw - camUp *
        hw).z);
    glTexCoord2f(1, 0); glVertex3f((moonPos + camRight * hw - camUp * hw).x, (moonPos + camRight * hw - camUp * hw).y, (moonPos + camRight * hw - camUp *
        hw).z);
    glTexCoord2f(1, 1); glVertex3f((moonPos + camRight * hw + camUp * hw).x, (moonPos + camRight * hw + camUp * hw).y, (moonPos + camRight * hw + camUp *
        hw).z);
    glTexCoord2f(0, 1); glVertex3f((moonPos - camRight * hw + camUp * hw).x, (moonPos - camRight * hw + camUp * hw).y, (moonPos - camRight * hw + camUp *
        hw).z);
    glEnd();
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);

    glPopAttrib();
}

void RenderCallback() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projMat, viewMat;
    instance_->camera_->GetProjectionMatrix(&projMat);
    instance_->camera_->GetViewMatrix(&viewMat);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projMat));

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(viewMat));

    RenderSky();

    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    instance_->lighting_->Update(time);

    for (int i = 0; i < (int)instance_->nodes.size(); i++) {
        if (instance_->nodes[i]->GetParent() == nullptr)
            instance_->nodes[i]->Render();
    }

    static float s_lastTime = 0.0f;
    float dt = time - s_lastTime;
    s_lastTime = time;
    if (dt > 0.1f) dt = 0.1f;

    glm::mat4 viewMat2;
    instance_->camera_->GetViewMatrix(&viewMat2);

    instance_->fireParticles_->Update(dt);
    instance_->smokeParticles_->Update(dt);
    instance_->emberParticles_->Update(dt);
    GLuint emberTex = (instance_->fireParticleTexID_ != 0)
        ? instance_->fireParticleTexID_
        : instance_->particleTexID_;

    instance_->fireParticles_->Render(viewMat2, instance_->particleTexID_);
    instance_->smokeParticles_->Render(viewMat2, instance_->particleTexID_);
    instance_->emberParticles_->Render(viewMat2, emberTex);
    glutSwapBuffers();
    numFrames++;
}

void ResizeCallback(int width, int height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    instance_->window_width_ = width;
    instance_->window_height_ = height;
    instance_->camera_->SetPerspectiveView(45.0f, (float)width / (float)height, 0.1f, 500.0f);
}

void KeyboardInputCallback(unsigned char key, int x, int y) {
    float speed = 0.5f;
    switch (key) {
    case 'w': case 'W': instance_->camera_->MoveForward(speed);  break;
    case 's': case 'S': instance_->camera_->MoveBackward(speed); break;
    case 'a': case 'A': instance_->camera_->moveLeft(speed);     break;
    case 'd': case 'D': instance_->camera_->MoveRight(speed);    break;
    case 'q': case 'Q': instance_->camera_->MoveUp(speed);       break;
    case 'e': case 'E': instance_->camera_->MoveDown(speed);     break;
    case '8':
        instance_->renderType = WIREFRAME;
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        break;
    case '9':
        instance_->renderType = FILL;
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        break;
    case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void SpecialKeyInputCallback(int key, int x, int y) {
    float angle = 5.0f;
    switch (key) {
    case GLUT_KEY_UP:    instance_->camera_->Pitch(-angle); break;
    case GLUT_KEY_DOWN:  instance_->camera_->Pitch(angle);  break;
    case GLUT_KEY_LEFT:  instance_->camera_->Yaw(-angle);   break;
    case GLUT_KEY_RIGHT: instance_->camera_->Yaw(angle);    break;
    }
    glutPostRedisplay();
}

void TimerCallback(int value) {
    glutPostRedisplay();
    glutTimerFunc(10, TimerCallback, 0);
}

void MouseMotionCallback(int x, int y) {
    if (!instance_ || !instance_->camera_) return;
    if (s_mouseWarping) { s_mouseWarping = false; return; }

    int cx = instance_->window_width_ / 2;
    int cy = instance_->window_height_ / 2;

    int idx = x - cx;
    int idy = y - cy;

    int threshX = instance_->window_width_ / 5;
    int threshY = instance_->window_height_ / 5;
    if (idx > threshX || idx < -threshX || idy > threshY || idy < -threshY) {
        s_mouseWarping = true;
        glutWarpPointer(cx, cy);
        return;
    }

    float dx = (float)idx * 0.35f;
    float dy = (float)idy * 0.35f;

    if (dx != 0.0f) instance_->camera_->Yaw(dx);
    if (dy != 0.0f) instance_->camera_->Pitch(dy);

    s_mouseWarping = true;
    glutWarpPointer(cx, cy);
    glutPostRedisplay();
}

void MouseWheelCallback(int /*wheel*/, int direction, int /*x*/, int /*y*/) {
    if (!instance_ || !instance_->camera_) return;
    const float zoomSpeed = 1.5f;
    if (direction > 0)
        instance_->camera_->MoveForward(zoomSpeed);
    else
        instance_->camera_->MoveBackward(zoomSpeed);
    glutPostRedisplay();
}
