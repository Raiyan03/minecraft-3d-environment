#version 150
in vec3 position;
uniform mat4 camera;
uniform mat4 model;
out vec3 world;

void main() {
    world = (model * vec4(position, 1.0)).xyz;
    gl_Position = camera * vec4(world, 1.0);
}
