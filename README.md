# Real-Time Rendering: OpenGL, OpenGL ES, WebGL and DirectX

My graphics programming work from the Real-Time Rendering (RTR) course: from creating a native window to lighting, framebuffer objects, tessellation and geometry shaders, across several platforms and APIs.

## Highlights

| Project | What it is | Source |
|---|---|---|
| **Destiny** (group demo) | Win32 + OpenGL 4.6 animated Antarctic scene with procedural terrain, atmospheric scattering, a snow blizzard, skeletal-animated penguins, Bézier camera paths and FBO post-processing | [Source](DemoSourceCodes/Framebuffer_Group_OpenGL_Source_Code/) |
| **Awaara** (group demo) | Animated story built with WebGL, using 3D models and audio | [Source](DemoSourceCodes/Framebuffer_Group_WebGL_Source_Code/) |
| **Fixed-function pipeline demo** | Multi-scene OpenGL demo in C, with audio and a scene manager | [Source](DemoSourceCodes/FFPDemo_Source_Code/) |

Destiny is a group project, and I contributed to parts of it, including snow and atmospheric scattering. My [study notes](DemoSourceCodes/Framebuffer_Group_OpenGL_Source_Code/SNOW_AND_SCATTERING_NOTES.md) explain how those techniques work, where they are simplified and what I would improve.

Awaara is also a group project. I added its Rayleigh and Mie sky scattering and Catmull-Rom spline camera paths.

<!-- TODO: add demo video links. -->

![White sphere rendered with the programmable pipeline](rtr6_045_harpreet_kaur/03-OpenGL/01-Windows/02-PP/09_WhiteSphere/WhiteSphere.png)

## Platforms and APIs

| Platform | API | Language | Folder |
|---|---|---|---|
| Windows | OpenGL (fixed-function and programmable) | C / C++ | [01-Windows](rtr6_045_harpreet_kaur/03-OpenGL/01-Windows/) |
| Linux (X Window System) | OpenGL (fixed-function and programmable) | C / C++ | [02-XWindows](rtr6_045_harpreet_kaur/03-OpenGL/02-XWindows/) |
| Android | OpenGL ES | Java | [03-Android](rtr6_045_harpreet_kaur/03-OpenGL/03-Android/) |
| Web | WebGL | JavaScript | [04-WebGL](rtr6_045_harpreet_kaur/03-OpenGL/04-WebGL/) |
| macOS | OpenGL | Objective-C / C++ | [05-MacOS](rtr6_045_harpreet_kaur/03-OpenGL/05-MacOS/) |
| iOS | OpenGL ES | Objective-C | [06-iOS](rtr6_045_harpreet_kaur/03-OpenGL/06-iOS/) |
| Windows | Direct3D | C++ | [04-DirectX](rtr6_045_harpreet_kaur/04-DirectX/) |

## Topics covered

- Transformations, orthographic and perspective projection, matrix stacks (solar system, robotic arm)
- Texturing
- Diffuse, per-vertex and per-fragment lighting, multiple moving lights, materials
- Framebuffer objects (render to texture)
- Tessellation and geometry shaders, interleaved vertex buffers

## Further experiments

Found in [Variations](rtr6_045_harpreet_kaur/03-OpenGL/01-Windows/02-PP/Variations/): shadow mapping, point shadows, physically based rendering, atmospheric scattering, volumetric clouds, rain and mesh loading.

## GPU computing

[CUDA](rtr6_045_harpreet_kaur/HPPSeminar/23_CUDA/) and [OpenCL](rtr6_045_harpreet_kaur/HPPSeminar/24_OpenCL/): device properties, vector addition and matrix multiplication.

## Foundations

- [C programming assignments](rtr6_045_harpreet_kaur/02-C_Assignments/)
- [FreeGLUT exercises](rtr6_045_harpreet_kaur/01-FreeGLUT/)

## Building

Most examples are self-contained, and many include a build script.

- **Windows (OpenGL):** run `build.bat` from a Visual Studio developer command prompt. The programmable-pipeline examples need GLEW; adjust the paths in the script to match your install.
- **Linux:** run `build.sh` (needs g++, X11, OpenGL and GLEW).
- **macOS:** run `build.sh` (needs clang).
- **Android / iOS:** open the project in Android Studio or Xcode.
- **WebGL:** open `Canvas.html` in a browser. Examples that load textures or models need a local web server.

## Author

Harpreet Kaur Sohal
