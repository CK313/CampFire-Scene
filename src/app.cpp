
#include <app.h>
#include <scene_builder.h>
#include <GL/freeglut.h>

int OpenGLApp::Init(int argc, char** argv) {
    instance_ = this;

    // --- GLUT window setup ---
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    window_width_ = 1024;
    window_height_ = 768;
    window_id_ = glutCreateWindow("Campfire Scene");

    // --- OpenGL state ---
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.02f, 0.02f, 0.08f, 1.0f);

    // --- Camera ---
    camera_ = new Camera();
    camera_->SetCamera(
        glm::vec3(15.0f, 8.0f, 15.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    camera_->SetPerspectiveView(45.0f, 1024.0f / 768.0f, 0.1f, 500.0f);

    // --- Subsystems ---
    manager_ = new GeometryManager();
    texManager_ = new TextureManager();
    lighting_ = new Lighting();
    lighting_->Init();
    fireParticles_ = nullptr;
    smokeParticles_ = nullptr;

    // --- Scene ---
    std::vector<SceneNode*> builtNodes = SceneBuilder::Build(manager_, texManager_);
    for (int i = 0; i < (int)builtNodes.size(); i++) {
        nodes.push_back(builtNodes[i]);
    }

    renderType = FILL;

    // --- GLUT callbacks ---
    glutDisplayFunc(RenderCallback);
    glutReshapeFunc(ResizeCallback);
    glutKeyboardFunc(KeyboardInputCallback);
    glutSpecialFunc(SpecialKeyInputCallback);
    glutTimerFunc(10, TimerCallback, 0);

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

void OpenGLApp::PrintOpenGLStats() {
    // placeholder
}

// -----------------------------------------------
// Free function callbacks (declared in app.h)
// -----------------------------------------------

void RenderCallback() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projMat, viewMat;
    instance_->camera_->GetProjectionMatrix(&projMat);
    instance_->camera_->GetViewMatrix(&viewMat);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projMat));

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(viewMat));

    // Update lighting AFTER modelview is loaded
    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    instance_->lighting_->Update(time);

    // Render root nodes only
    for (int i = 0; i < (int)instance_->nodes.size(); i++) {
        if (instance_->nodes[i]->GetParent() == nullptr) {
            instance_->nodes[i]->Render();
        }
    }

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
    float angle = 2.0f;
    switch (key) {
    case GLUT_KEY_UP:    instance_->camera_->Pitch(-angle); break;
    case GLUT_KEY_DOWN:  instance_->camera_->Pitch(angle); break;
    case GLUT_KEY_LEFT:  instance_->camera_->Yaw(-angle);   break;
    case GLUT_KEY_RIGHT: instance_->camera_->Yaw(angle);   break;
    }
    glutPostRedisplay();
}

void TimerCallback(int value) {
    glutPostRedisplay();
    glutTimerFunc(10, TimerCallback, 0);
}