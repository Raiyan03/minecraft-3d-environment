#include "render.h"
#include <algorithm>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace {
Simulation scene;
std::unique_ptr<Renderer> renderer;
View mode = View::Follow;
bool up, down, leftKey, rightKey;
int width = 1280, height = 720;
int lastTime;

void display() {
    renderer->draw(scene, mode, float(width) / height);
    glutSwapBuffers();
}

void resize(int w, int h) {
    width = std::max(w, 1);
    height = std::max(h, 1);
    glViewport(0, 0, width, height);
}

void arrow(int key, bool held) {
    switch (key) {
        case GLUT_KEY_UP: up = held; break;
        case GLUT_KEY_DOWN: down = held; break;
        case GLUT_KEY_LEFT: leftKey = held; break;
        case GLUT_KEY_RIGHT: rightKey = held; break;
    }
}

void press(int key, int, int) {
    arrow(key, true);
    switch (key) {
        case GLUT_KEY_F1: mode = View::Follow; break;
        case GLUT_KEY_F2: mode = View::Overhead; break;
        case GLUT_KEY_F3: mode = View::FirstPerson; break;
        case GLUT_KEY_F4: mode = View::Selfie; break;
    }
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27: glutLeaveMainLoop(); break;
        case 's': case 'S': scene.hour = std::fmod(scene.hour + 0.125f, 1.f); break;
        case ' ': scene.paused = !scene.paused; break;
        case 'r': case 'R': scene = Simulation{}; mode = View::Follow; break;
    }
}

void tick(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    // Bound collision steps even if rendering stalls.
    int remaining = std::clamp(now - lastTime, 0, 100);
    lastTime = now;
    while (remaining > 0) {
        int step = std::min(remaining, 8);
        scene.update(step / 1000.f, up - down, leftKey - rightKey);
        remaining -= step;
    }
    glutPostRedisplay();
    glutTimerFunc(16, tick, 0);
}

// Capture the back buffer before swapping. OpenGL stores the bottom row first.
bool capture(View view, const char* path) {
    renderer->draw(scene, view, float(width) / height);
    std::vector<unsigned char> data(width * height * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, data.data());
    std::ofstream out(path, std::ios::binary);
    out << "P6\n" << width << ' ' << height << "\n255\n";
    for (int row = height - 1; row >= 0; --row)
        out.write(reinterpret_cast<char*>(data.data() + row * width * 3), width * 3);
    out.close();
    return out.good() && glGetError() == GL_NO_ERROR &&
           *std::max_element(data.begin(), data.end()) > 100;
}
}

int main(int argc, char** argv) {
    bool snapshots = argc == 2 && std::string(argv[1]) == "--capture";
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitContextVersion(3, 2);
    glutInitContextProfile(GLUT_CORE_PROFILE);
    glutInitWindowSize(width, height);
    glutCreateWindow("Blockyard");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK || !GLEW_VERSION_3_2) {
        std::cerr << "OpenGL 3.2 and GLEW are required.\n";
        return 1;
    }
    glGetError(); // Clear any core-profile error left by GLEW initialization.
    renderer = std::make_unique<Renderer>();
    glutCloseFunc([] { renderer.reset(); });
    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(press);
    glutSpecialUpFunc([](int key, int, int) { arrow(key, false); });
    glutIgnoreKeyRepeat(1);
    if (snapshots) {
        resize(width, height);
        bool ok = capture(View::Follow, "build/courtyard.ppm")
               && capture(View::Overhead, "build/overhead.ppm")
               && capture(View::Selfie, "build/selfie.ppm");
        scene.hour = 0.5f;
        ok = ok && capture(View::FirstPerson, "build/night.ppm");
        renderer.reset();
        return ok ? 0 : 1;
    }
    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, tick, 0);
    glutMainLoop();
    return 0;
}
