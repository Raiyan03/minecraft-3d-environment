#pragma once
#include "simulation.h"

class Renderer {
public:
    Renderer();
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    void draw(const Simulation& scene, View mode, float aspect) const;

private:
    GLuint program, vao, buffer;
    GLint model, colour, camera, sun, daylight, feet;
    void box(vec3 centre, vec3 size, vec3 tint, const mat4& parent = mat4()) const;
    void character(const Actor& actor, vec3 jacket) const;
};
