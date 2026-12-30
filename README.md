# FPS-Engine

FPS-Engine is a C++ and OpenGL game engine for making first-person shooters.
It has physics, skeletal animation, 3D audio, and scenes and prefabs you can edit as JSON.
The included shooting range demo lets you try out different guns with automatic, semi-auto,
bolt-action and pump-action firing, plus aiming down sights, recoil and shell-by-shell reloading.

## Instructions (Windows)
1. Install [CMake](https://cmake.org/download/) and add it to PATH.
2. Install Visual Studio with the "Desktop development with C++" workload.
3. Run `build.bat`. The first build takes a few minutes.
4. Open `out/release/FPSGameEngine.exe`.

You can also open the folder in Visual Studio and press the green play button.

## Credits

### Engine Foundation
Much of this engine's architecture is adapted from
[Game Engine Development with C++ and OpenGL](https://www.udemy.com/course/game-engine-development-with-c-and-opengl/)
by Alex Kulbitsky on Udemy.

### Models
- `sten_gunmachine_carbine/scene.gltf`: This work is based on
  ["Sten Gun(Machine Carbine)"](https://sketchfab.com/3d-models/sten-gunmachine-carbine-f61b01edd0e74cd8bd6217a3b2e6afb4)
  by [BadassCreeper](https://sketchfab.com/badasscreeper),
  licensed under [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
- `shooting_range_target/scene.gltf`: This work is based on
  ["Shooting Range Target"](https://sketchfab.com/3d-models/shooting-range-target-bdc995c9e3c8494fbffb7f5758a8567a)
  by [AJ](https://sketchfab.com/ArneJans),
  licensed under [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
- `low_poly_swat/swat.glb`: [SWAT](https://poly.pizza/m/Btfn3G5Xv4) by Quaternius (CC0)
- `grenade/scene.gltf`: This work is based on
  ["Grenade"](https://sketchfab.com/3d-models/grenade-0d3ae94a74b747c7b725479acdd4fea2)
  by [DJMaesen](https://sketchfab.com/bumstrum),
  licensed under [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
- `pistol_stylized_low_poly/scene.gltf`: This work is based on
  ["Stylized Low Poly Botanic Pistol"](https://sketchfab.com/3d-models/stylized-low-poly-botanic-pistol-f175ca2168404919983af2b26fef4b9f)
  by [commiessar](https://sketchfab.com/commiessar),
  licensed under [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
  Modified: changed the resting pose.
- `sniper_rifle_low-poly/scene.gltf`: This work is based on
  ["low-poly sniper rifle"](https://sketchfab.com/3d-models/low-poly-sniper-rifle-e06f2fadc3494de5b85c4d0ee40c639d)
  by [Fermit0](https://sketchfab.com/fermit04ka),
  licensed under [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
- `shotgun_low_poly/scene.gltf`: This work is based on
  ["Shotgun Low Poly Rigg"](https://sketchfab.com/3d-models/shotgun-low-poly-rigg-52c0593f63314bfe9a5027511ffb84fc)
  by [Brocagames](https://sketchfab.com/Brocagames),
  licensed under [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
  Modified: changed the resting pose, added shorter animations made from the originals.

### Textures
- `checker_dark.png`, `checker_light.png`: from
  [Prototype Textures](https://kenney.nl/assets/prototype-textures) by Kenney (CC0)

### Fonts
- `OperationNapalm-Regular.ttf`, `OperationNapalm-Italic.ttf`:
  [Operation Napalm](https://ggbot.itch.io/operation-napalm-font) by GGBotNet (CC0),
  also on [GitHub](https://github.com/ggbotnet/fonts-cc0)

### Sounds
- `jump.wav`: [jump.wav](https://freesound.org/s/380471/) by acebrian (CC0)
- `step.wav`: [FPS Footsteps Loop](https://freesound.org/s/816019/) by qubodup (CC0)
- `shoot.wav`: [m4carbine_fire](https://freesound.org/s/865985/) by db465 (CC0)

### Libraries
- GLFW, GLEW, GLM, Bullet Physics, miniaudio, stb_image, cgltf and nlohmann/json
- FreeType: Portions of this software are copyright © 2025 The FreeType Project
  (www.freetype.org). All rights reserved.

See `engine/thirdparty` for their licenses.

## AI Disclosure
AI coding tool (Claude) was used to help write and test code in this project,
mainly the gameplay systems (guns, movement, scenes, and prefabs) and some engine
features, such as skeletal animation. AI was also used to adjust the poses and
animations of the gun models.

The models, textures, fonts, and sounds come from the creators listed in Credits.

## License
This project is for personal and educational use.

- You may use, modify and share the code for personal or educational projects,
  as long as you credit this repo and the original course (see Credits).
- Commercial use is not allowed without permission. Parts of the engine are adapted
  from Alex Kulbitsky's course, so those parts need his permission too.
- Third-party libraries and assets keep their own licenses.

The code is provided as is, without any warranty.
