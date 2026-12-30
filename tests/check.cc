#include "simulation.h"
#include <cassert>
#include <iostream>

int main() {
    Simulation s;
    assert(s.canMove(0, {0, 0, -5, 1})); // Walk under the lintel.
    assert(!s.canMove(0, {3, 0, -5, 1}));
    assert(!s.canMove(0, {19.1, 0, 0, 1}));
    assert(!s.canMove(0, s.actors[1].position));
    s.actors[0].position = {19, 0, 0, 1};
    assert(s.move(0, {0.1, 0, 0.1, 0}));
    assert(s.actors[0].position.x == 19 && s.actors[0].position.z > 0);
    s.paused = true;
    for (int i = 0; i < 400; ++i)
        s.update(1.f / 120, 0, 0);
    assert(s.hour == 0);
    assert(s.actors[1].waypoint == 1 && s.actors[2].waypoint == 1);
    Simulation walk;
    for (int i = 0; i < 600; ++i)
        walk.update(0.008f, 1, 0);
    // The player crosses the doorway, then stops at the back wall.
    assert(walk.actors[0].position.z >= -15.5f);
    assert(walk.actors[0].position.z < -15.4f);
    assert(walk.actors[0].phase == 0);
    assert(walk.hour > 0.11f && walk.hour < 0.13f);
    Camera front(walk.actors[0], View::Selfie, 1);
    assert(!front.showPlayer);
    Camera follow(walk.actors[0], View::Follow, 1);
    assert(follow.showPlayer);
    std::cout << "Collision, sliding, patrol and clock checks passed.\n";
}
