#include "render.h"
#include <algorithm>

Renderer::Renderer() {
    program = InitShader("shaders/scene.vert", "shaders/scene.frag");
    model = glGetUniformLocation(program, "model");
    colour = glGetUniformLocation(program, "colour");
    camera = glGetUniformLocation(program, "camera");
    sun = glGetUniformLocation(program, "sun");
    daylight = glGetUniformLocation(program, "daylight");
    feet = glGetUniformLocation(program, "feet[0]");

    // All geometry shares a unit cube. Each pair of triangles is one flat face.
    const float vertices[][3] = {
        {-1,-1,-1}, {1,-1,-1}, {1,-1,1}, {-1,-1,1},
        {-1,1,-1}, {1,1,-1}, {1,1,1}, {-1,1,1}
    };
    const int faces[][4] = {
        {0,1,2,3}, {7,6,5,4}, {0,4,5,1}, {3,2,6,7}, {1,5,6,2}, {0,3,7,4}
    };
    float data[108];
    int n = 0;
    for (const auto& face : faces)
        for (int index : {0,1,2,0,2,3})
            for (float value : vertices[face[index]])
                data[n++] = value * 0.5f;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(data), data, GL_STATIC_DRAW);
    GLuint position = glGetAttribLocation(program, "position");
    glEnableVertexAttribArray(position);
    glVertexAttribPointer(position, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}

Renderer::~Renderer() {
    glDeleteBuffers(1, &buffer);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);
}

void Renderer::box(vec3 centre, vec3 size, vec3 tint, const mat4& parent) const {
    mat4 transform = parent * Translate(centre.x, centre.y, centre.z)
                            * Scale(size.x, size.y, size.z);
    glUniformMatrix4fv(model, 1, GL_TRUE, transform);
    glUniform3fv(colour, 1, tint);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void Renderer::character(const Actor& actor, vec3 jacket) const {
    const vec3 navy(0.14, 0.2, 0.3), cream(1, 0.91, 0.69);
    mat4 root = Translate(actor.position) * RotateY(actor.yaw);
    box({0,2.25,0}, {1,1.5,0.58}, jacket, root);
    box({0,3.5,0}, {1.18,1.05,1.1}, jacket, root);
    box({0,3.46,-0.52}, {1.04,0.68,0.2}, navy, root);
    box({0,2.96,0}, {1.22,0.22,1.12}, cream, root);
    box({0,2.24,0.42}, {0.86,1.1,0.42}, navy, root);
    box({0,2.43,0.65}, {0.64,0.16,0.08}, cream, root);

    // Shoulders and hips rotate in opposite phases about their local pivots.
    for (float side : {-1.f, 1.f}) {
        box({side * 0.23f,3.49,-0.63}, {0.14,0.26,0.03}, {0.56,1,1}, root);
        float swing = side * 30 * std::sin(actor.phase);
        mat4 arm = root * Translate(side * 0.75f, 2.95, 0) * RotateX(swing);
        mat4 leg = root * Translate(side * 0.25f, 1.5, 0) * RotateX(-swing);
        box({0,-0.55,0}, {0.47,1.1,0.54}, jacket, arm);
        box({0,-1.28,0}, {0.46,0.36,0.52}, navy, arm);
        box({0,-0.75,0}, {0.47,1.5,0.52}, navy, leg);
        box({0,-1.32,-0.06}, {0.48,0.36,0.68}, jacket, leg);
    }
}

void Renderer::draw(const Simulation& scene, View mode, float aspect) const {
    Camera lens(scene.actors[0], mode, aspect);
    mat4 vp = lens.projection * lens.view;
    glUniformMatrix4fv(camera, 1, GL_TRUE, vp);

    float angle = scene.hour * 2 * M_PI;
    float light = std::clamp(0.5f + 0.75f * std::cos(angle), 0.f, 1.f);
    vec3 sky = vec3(0.04,0.08,0.2) * (1-light) + vec3(0.35,0.76,0.97) * light
             + vec3(0.65,0.12,0) * (4*light*(1-light));
    glClearColor(sky.x, sky.y, sky.z, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUniform3f(sun, std::sin(angle), std::cos(angle), 0.68);
    glUniform1f(daylight, light);
    float positions[6];
    for (unsigned i = 0; i < scene.actors.size(); ++i) {
        positions[2*i] = scene.actors[i].position.x;
        positions[2*i+1] = scene.actors[i].position.z;
    }
    glUniform2fv(feet, 3, positions);

    const vec3 wood(0.5,0.28,0.19), roof(0.15,0.32,0.38), snow(0.97,0.96,0.82);
    box({0,-0.5,0}, {50,1,50}, {0.47,0.77,0.36});
    for (const auto& w : walls)
        box((w.lo+w.hi)*0.5f, w.hi-w.lo, {0.97,0.69,0.42});
    if (mode != View::Overhead) {
        for (int i = 0; i < 5; ++i)
            box({0,6.85f+i*0.7f,-11}, {13.8f-i*2.5f,0.7,13.8}, roof);
        box({0,5.55,-11}, {0.7,0.7,0.7}, {1,0.91,0.54});
    }
    for (float side : {-1.f, 1.f}) {
        for (float x : {2.15f,5.8f})
            box({side*x,3.25,-5}, {0.4,6.5,0.55}, wood);
        box({side*4,3.6,-4.95}, {2.35,2.25,0.2}, wood);
        for (float x : {3.5f,4.5f})
            for (float y : {3.1f,4.1f})
                box({side*x,y,-4.82}, {0.86,0.85,0.1}, {1,0.84,0.42});
    }
    box({0,5.3,-4.9}, {4.65,0.6,0.6}, wood);

    // Repeat a timber fence and staggered pines around the four edges.
    for (int edge = 0; edge < 4; ++edge) {
        mat4 side = RotateY(90 * edge);
        for (int i = -5; i <= 5; ++i) {
            float x = i * 4;
            box({x,1,-20}, {0.45,2,0.45}, wood, side);
            float h = 5 + ((i+5)*7+edge*3)%9;
            float z = -25 - (i%3)*1.5f;
            box({x,2,z}, {1,4,1}, wood, side);
            for (int j = 0; j < 3; ++j) {
                float width = 5.3f - j*1.35f;
                box({x,h*(0.46f+j*0.21f),z}, {width,h*0.3f,width},
                    {0.09f+j*0.04f,0.46f+j*0.09f,0.36f+j*0.03f}, side);
            }
        }
        for (float y : {0.6f,1.5f})
            box({0,y,-20}, {40,0.33,0.28}, wood, side);
        for (int i = 0; i < 4; ++i)
            box({-36.f+i*23,16.f+(i%3)*5,-52}, {13,1.8,6}, snow, side);
    }
    if (lens.showPlayer)
        character(scene.actors[0], {1,0.38,0.12});
    character(scene.actors[1], {0.12,0.78,0.93});
    character(scene.actors[2], {0.98,0.72,0.11});
}
