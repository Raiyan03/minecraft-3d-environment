#include "simulation.h"
#include <algorithm>

namespace {
constexpr float radius = 1;
constexpr float halfSize = 20;

bool obstructed(vec4 p, float r, float height) {
    if (std::abs(p.x) + r > halfSize || std::abs(p.z) + r > halfSize)
        return true;

    for (const auto& wall : walls) {
        if (wall.lo.y >= p.y + height || wall.hi.y <= p.y)
            continue;
        float dx = p.x - std::clamp(p.x, wall.lo.x, wall.hi.x);
        float dz = p.z - std::clamp(p.z, wall.lo.z, wall.hi.z);
        if (dx * dx + dz * dz < r * r)
            return true;
    }
    return false;
}
}

bool Simulation::canMove(unsigned self, vec4 target) const {
    if (obstructed(target, radius, 4))
        return false;
    for (unsigned i = 0; i < actors.size(); ++i) {
        if (i == self)
            continue;
        vec4 d = target - actors[i].position;
        if (d.x * d.x + d.z * d.z < 4 * radius * radius)
            return false;
    }
    return true;
}

bool Simulation::move(unsigned self, vec4 delta) {
    auto& actor = actors[self];
    // Try the complete step first, then slide along an unobstructed axis.
    for (vec4 step : {delta, vec4(delta.x, 0, 0, 0), vec4(0, 0, delta.z, 0)}) {
        float distance = std::hypot(step.x, step.z);
        if (distance > 0 && canMove(self, actor.position + step)) {
            actor.position = actor.position + step;
            actor.phase = std::fmod(actor.phase + distance * 2, 2 * M_PI);
            return true;
        }
    }
    actor.phase = 0;
    return false;
}

void Simulation::update(float dt, int direction, int turn) {
    if (!paused)
        hour = std::fmod(hour + dt / 40, 1.f);

    auto& player = actors[0];
    player.yaw = std::remainder(player.yaw + turn * 125.f * dt, 360.f);
    move(0, player.forward() * (direction * 5.f * dt));

    for (unsigned i = 1; i < actors.size(); ++i) {
        auto& npc = actors[i];
        float side = i == 1 ? -1 : 1;
        const vec4 path[] = {{5 * side, 0, 8, 1}, {11 * side, 0, 8, 1},
                             {11 * side, 0, -2, 1}, {5 * side, 0, -2, 1}};
        vec4 d = path[npc.waypoint] - npc.position;
        float distance = std::hypot(d.x, d.z);
        if (distance < 0.01f) {
            npc.waypoint = (npc.waypoint + 1) % 4;
            continue;
        }
        npc.yaw = std::atan2(-d.x, -d.z) / DegreesToRadians;
        move(i, d * std::min(1.f, 3 * dt / distance));
    }
}

Camera::Camera(const Actor& player, View mode, float aspect) {
    vec4 target = player.position + vec4(0, 3.65, 0, 0);
    if (mode == View::Overhead) {
        target = vec4(0, 0, 0, 1);
        view = LookAt(target + vec4(0, 30, 0, 0), target, {0, 0, -1, 0});
        float span = std::max(21.f, 21.f / aspect);
        projection = Ortho(-span * aspect, span * aspect, -span, span, 0.1, 120);
        return;
    }
    projection = Perspective(55, aspect, 0.1, 120);
    vec4 eye = player.position + vec4(0, 3.5, 0, 0);
    vec4 forward = player.forward();
    if (mode == View::FirstPerson) {
        showPlayer = false;
        target = eye + forward;
    } else {
        // Shorten the boom before it crosses a wall or the courtyard fence.
        float sign = mode == View::Follow ? -1 : 1;
        for (int i = 1; i <= 90; ++i) {
            vec4 next = eye + forward * (sign * 0.1f) + vec4(0, 0.022f, 0, 0);
            if (obstructed(next, 0.25f, 0.25f))
                break;
            eye = next;
        }
        vec4 offset = eye - player.position;
        if (std::hypot(offset.x, offset.z) < 2.5f) {
            showPlayer = false;
            eye = player.position + vec4(0, 3.5, 0, 0);
            target = eye - forward * sign;
        }
    }
    view = LookAt(eye, target, {0, 1, 0, 0});
}
