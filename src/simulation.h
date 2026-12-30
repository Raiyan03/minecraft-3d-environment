#pragma once

#include <Angel.h>
#include <array>

struct Wall {
    vec3 lo, hi;
};

// The same bounds drive rendering, collision and camera obstruction checks.
inline const std::array<Wall, 6> walls{{
    {{-6, 0, -17}, {6, 6.5, -16.5}},
    {{-6, 0, -17}, {-5.5, 6.5, -5}},
    {{5.5, 0, -17}, {6, 6.5, -5}},
    {{-6, 0, -5.5}, {-2, 6.5, -5}},
    {{2, 0, -5.5}, {6, 6.5, -5}},
    {{-2, 5, -5.5}, {2, 6.5, -5}}
}};

struct Actor {
    vec4 position;
    float yaw = 0;
    float phase = 0;
    unsigned waypoint = 0;

    vec4 forward() const { return RotateY(yaw) * vec4(0, 0, -1, 0); }
};

struct Simulation {
    std::array<Actor, 3> actors{{
        {{0, 0, 7, 1}}, {{-5, 0, 1, 1}, 180}, {{5, 0, 1, 1}, 180}
    }};
    float hour = 0; // Fraction of a 40-second cycle, starting at noon.
    bool paused = false;

    bool canMove(unsigned self, vec4 target) const;
    bool move(unsigned self, vec4 delta);
    void update(float dt, int direction, int turn);
};

enum class View { Follow, Overhead, FirstPerson, Selfie };

struct Camera {
    mat4 view, projection;
    bool showPlayer = true;
    Camera(const Actor& player, View mode, float aspect);
};
