# Blockyard

An interactive 3D courtyard built with C++17 and OpenGL 3.2. Guide a blocky explorer through a timber lodge, watch two robots patrol the yard, and switch cameras as daylight fades.

**[Watch the 66-second demo](docs/blockyard-demo.mp4?raw=true)** · MP4 · 720p · On-screen explanations, no audio

[![Play the Blockyard demo showing the courtyard, patrol robots and lodge](docs/courtyard.png)](docs/blockyard-demo.mp4?raw=true)

The walkthrough uses scripted inputs in the OpenGL renderer. Some shots change speed to make the motion easier to follow.

| Start | In the demo |
| --- | --- |
| 0:03 | Walking, turning and joint animation from two camera angles |
| 0:13 | Overhead patrol routes and sliding along a wall into the doorway |
| 0:25 | First-person tour of the lodge and its interior light |
| 0:35 | A full day in seven seconds, followed by manual clock controls |
| 0:47 | Procedural ground, robot collisions, camera distance and reset |

## Run on Linux

On Ubuntu or Ubuntu under WSL with GUI support, run these commands from the repository root. The graphics driver must support an OpenGL 3.2 core context.

```sh
sudo apt update
sudo apt install build-essential freeglut3-dev libglew-dev
make -j4
make run
```

The executable reads GLSL files from `shaders/` relative to the working directory.

## Try it

Walk straight ahead through the arch. Press **F2** to see the roof disappear and inspect the room from above. Switch to **F3** and press **Space** to freeze the clock. Tap **S** to step through the lighting cycle and compare the outdoor light with the lamp inside.

| Key | Action |
| --- | --- |
| ↑ / ↓ | Walk forward or backward |
| ← / → | Turn while standing or walking |
| F1 / F2 | Follow camera / overhead map |
| F3 / F4 | First-person / front-facing camera |
| Space / S | Pause or resume the clock / advance by one eighth of a day |
| R / Esc | Reset the scene / exit |

| Overhead map | First person at night | Front-facing camera |
| --- | --- | --- |
| ![Roof hidden in map view](docs/overhead.png) | ![Interior light at night](docs/night.png) | ![Explorer facing the camera](docs/selfie.png) |

## How it works

- **Animation** — [The renderer](src/render.cc) reuses one cube mesh. Arms and legs inherit the character transform and rotate around shoulder and hip pivots. Distance traveled drives the swing, so a blocked character stops walking.
- **Collision** — [The simulation](src/simulation.cc) tests circular footprints against other actors and the closest points on wall boxes. If a diagonal move fails, it tries each axis separately so the player can slide along a wall.
- **Cameras** — The follow and front-facing cameras shorten their offset near walls. The overhead camera uses an orthographic projection to keep distances consistent across the map.
- **Lighting** — [The fragment shader](shaders/scene.frag) combines a moving sun, procedural grass and gravel, soft contact shading under characters, and a distance-attenuated lamp inside the lodge. A full day takes 40 seconds.

The simulation assumes flat ground. Patrols follow fixed waypoints and can wait behind the player. The contact shading approximates shadows under actors without a shadow map.

## Checks

```sh
make test
./build/blockyard --capture
```

The simulation tests run without a display. The capture command needs an OpenGL display and writes four PPM frames to `build/`. The [Linux workflow](.github/workflows/build.yml) runs both checks using a virtual display and Mesa software rendering for the captures.

## Credits

Blockyard is a portfolio adaptation of a team computer graphics project. The original repository records contributions by Jared Belisle, Raiyan Anwar and `saam4210`. The original team project provided the character movement, patrols, collision model, camera modes and indoor/outdoor lighting concept.

The portfolio edition reorganizes simulation and rendering, adds a shared cube renderer, replaces external skins and grass images with geometry and procedural shading, and adds repeatable tests and frame capture.

[Angel's OpenGL example utilities](third_party/angel) supply the vector, matrix and shader-loading helpers. Local changes correct the homogeneous vector constructor and release shader objects after attachment.
