# Destiny – OpenGL Demo (Framebuffer Group) · Project Overview

A Win32 + OpenGL 4.6 animated demo. It shows an Antarctic scene with procedurally generated
terrain, a sky with atmospheric scattering, a snow blizzard, and skeletal-animated penguins
(loaded with Assimp). The camera follows Bézier paths. The 3D scene is rendered into an
off-screen **framebuffer (FBO)** and then drawn as a full-screen quad with a vignette
fade. Title and credit cards are drawn on top, and background music plays the whole time.

---

## 1. Build & Run

| Step | Command (from [Build.bat](Build.bat)) |
|------|----------------------------------------|
| Compile | `cl.exe /c /EHsc /I <glew>\include /I <vcpkg>\installed\x64-windows\include OGL.cpp` |
| Resources | `rc.exe OGL.rc` → `OGL.res` |
| Link | `link.exe OGL.obj OGL.res User32.lib GDI32.lib /LIBPATH:<glew lib> /LIBPATH:<vcpkg lib>` |
| Run | `OGL.exe` |

Extra libs are pulled in by `#pragma comment(lib, …)` in `OGL.cpp`: `Winmm.lib`, `glew32.lib`,
`OpenGL32.lib`, `assimp-vc143-mt.lib`, `Sphere.lib`.

> **Note:** `Build.bat` uses hard-coded paths (`C:\glew-2.1.0-win32\…` and
> `C:\RTR_06\FramebufferGroup_FinalDemo\Template\vcpkg\…`). These are not this folder's paths,
> so update them before you rebuild on this machine.

---

## 2. File-by-File Reference

### Source code
| File | Role |
|------|------|
| [OGL.cpp](OGL.cpp) | **The whole application** (~5.7k lines): WinMain, message loop, every rendering class, scene logic, and cleanup. See §3. |
| [OGL.h](OGL.h) | Declares the "architecture" classes: `FBOEffect` (abstract FBO base), `RenderSceneClass`, `MasterScreenClass`, `TextureScreenClass`. Also defines `MYICON 101`. |
| [OGL.rc](OGL.rc) | Resource script. Embeds the window icon (`Mushroom.ico`). |
| [vmath.h](vmath.h) | Header-only vector/matrix math (`vec3`, `mat4`, `perspective`, `lookat`, …), from the OpenGL SuperBible. |
| [stb_image.h](stb_image.h) | Header-only image loader (`STB_IMAGE_IMPLEMENTATION` is defined in OGL.cpp). Loads the PNG title cards. |
| [Sphere.h](Sphere.h) + [Sphere.lib](Sphere.lib) | Pre-built sphere mesh generator (`getSphereVertexData`, `getNumberOfSphereElements`). Used by `AtmosphericScattering` for the sky dome and sun. |
| [Build.bat](Build.bat) | Compile, resource, link, and run script for the MSVC command line. |

### Runtime assets (loaded by OGL.cpp)
| File | Used by |
|------|---------|
| `Penguin.glb` | `Model::loadModel()`: 1 main penguin + 10 crowd penguins. It contains meshes, embedded textures, a 46-bone skeleton, and 8 animations (Bray, Idle, Swim, Preen, Shake, Sit, Sleep, Walk). |
| `Destiny_Music.wav` | `PlaySoundA()` in `display()` on the first frame. |
| `Logo.png` | Title card 0 |
| `Title.png` | Title card 1 |
| `Members1.png`, `Members2.png` | Title cards 2–3 |
| `GL.png` | Title card 4 |
| `Music.png` | Title card 5 |
| `References.png` | Title card 6 |
| `SpecialThanks.png` | Title card 7 |
| `ValuableGuidance.png` | Title card 8 |
| `IgnitedBy.png` | Title card 9 |
| `ThankYou.png` | Title card 10 |
| `Mushroom.ico` | Window icon (compiled in through `OGL.rc`). |

### Runtime DLLs (must sit next to `OGL.exe`)
| File | Why |
|------|-----|
| `assimp-vc143-mt.dll` | Assimp model importer |
| `draco.dll`, `kubazip.dll`, `minizip.dll`, `poly2tri.dll`, `pugixml.dll`, `zlib1.dll` | Assimp's own runtime dependencies (vcpkg build) |
| *(glew32.dll)* | Expected on PATH or next to the exe. It is **not** in this folder. |

### Build output / tooling
| Item | Role |
|------|------|
| `OGL.exe` | The pre-built demo executable. |
| `vcpkg/` | Local vcpkg checkout (~8.7 GB). Only `vcpkg/installed/x64-windows` (Assimp headers + `.lib`) is needed to compile. Everything else is vcpkg's source, build trees, and downloads. |
| `log.txt` | *(created at runtime)* Log file written through the global `gFILE`. |

---

## 3. Inside `OGL.cpp`

```mermaid
flowchart TD
    WinMain --> initialize
    initialize --> Models["Model x11 (Penguin.glb)"]
    initialize --> Cams["GenericBezier cameraObj / cameraObj2"]
    initialize --> FX["Terrain, AtmosphericScattering, SnowBlizzard"]
    initialize --> Arch["MasterScreenClass + TextureScreenClass"]
    WinMain -->|game loop| display
    WinMain -->|game loop| update
    display --> MSdraw["MasterScreenClass::draw"]
    MSdraw --> RSdraw["RenderSceneClass::draw (into FBO 2560x1440)"]
    RSdraw --> Scene["Penguins, Sky, Terrain, Snow"]
    MSdraw --> Quad["Full-screen quad + vignette"]
    display --> TSdraw["TextureScreenClass::draw (title/credit cards)"]
```

### Classes and functions (top to bottom)
| Section | Lines (approx.) | Purpose |
|---------|-----------------|---------|
| Includes, macros, globals | 1–160 | Win32/GL handles, attribute enum, camera vectors (`gCameraEye/Target/Up`), scene flags, object pointers |
| `GenericBezier` | ~163 | Builds an N-point Bézier curve from Pascal coefficients. `getCurrentPoint()` moves the camera along it. It can also draw the curve as a debug line. |
| `MeshData`, `BoneInfo`, `NodeData`, `AnimationChannel`, `Animation` | ~516–575 | Data structures for skinned meshes and keyframe animation |
| `Model` | ~576 | Loads models through Assimp, uploads textures, does skeletal animation (up to 200 bones), `playAnimation(i)`, `update(dt)`, `draw()` |
| `AtmosphericScattering` | ~1748 | Sky dome and sun built from `Sphere.lib`, with scattering shaders |
| `Terrain` | ~2305 | Snowy terrain made by tessellating a **procedurally generated** 1024² heightmap (`GenerateAntarcticHeightmap`). The old `height_map.png` loader is commented out. |
| `SnowBlizzard` | ~3116 | Snow particle system. It starts when `snowStarted = true` in scene 2. |
| `FBOEffect` / `RenderSceneClass` | ~3510–3646 | Renders all 3D objects into the FBO. `update()` drives camera motion for each scene. |
| `MasterScreenClass` | ~3656–4190 | Owns the FBO texture and draws it full-screen with a vignette radius/softness fade. **The scene state machine lives here** (`sceneNumber`, `fadeFlag`). |
| `TextureScreenClass` | ~4192–5035 | Fades the 11 PNG title/credit cards in and out (`textureIndex` 0–10) |
| `WinMain` | ~5042 | Opens `log.txt`, registers the window class, and runs the game loop (`display` + `update`) |
| `WndProc` | ~5137 | Keyboard, resize, and close handling |
| `ToggleFullscreen` | ~5278 | Switches between windowed and fullscreen (the first frame forces fullscreen) |
| `initialize` | ~5316 | Pixel format, WGL context, GLEW, then creates every model, camera, effect, and screen object |
| `createFBO` | ~5478 | Creates the FBO with a color texture and a depth renderbuffer |
| `loadSTBTexture` | ~5531 | Loads a PNG into a `GL_TEXTURE_2D` with stb_image |
| `resize` / `update` / `display` / `uninitialize` | ~5580–5695 | Per-frame logic and cleanup |

### Scene flow (driven by `MasterScreenClass::update`)
| Scene | What happens |
|-------|--------------|
| **0 – Intro** | The camera rises, then follows `cameraObj` (Bézier) down from the mountain toward the main penguin. Logo and Title cards play. Fade out after the Members card. |
| **1 – Colony** | The camera follows `cameraObj2` around 10 crowd penguins, each playing a different animation. The blizzard starts. |
| **2 – March** | The crowd penguins walk off. The main penguin sits, brays, then walks away. Credit cards play (`textureIndex` 2 → 10), then `endDemo` triggers the final fade. |
| **3 – End** | Black screen / end. |

---

## 4. Cleanup Performed

| Deleted | Reason |
|---------|--------|
| `assimp-vc143-mt.pdb`, `draco.pdb`, `minizip.pdb`, `pugixml.pdb`, `zlib.pdb` (~88 MB) | Debug symbols, not needed to build or run |
| `OGL.obj`, `OGL.res` | Intermediate build output, recreated by `Build.bat` |
| `log.txt` | Runtime log, recreated on every run |
| `marble.bmp` | Embedded as a `MARBLE` bitmap resource but never referenced in code. Its line was removed from `OGL.rc`. |
| `stb_image_write.h` | Included but no `stbi_write_*` function was used. Its `#include` was removed from `OGL.cpp`. |

`vcpkg/` was left untouched on purpose. `vcpkg/installed/x64-windows` is the only local copy
of the Assimp headers and library.

### Dead code removed from `OGL.cpp` (769 lines)
- `GenericBSpline` class and its forward declaration (never instantiated).
- `Cubemap` class, `cubemapObj`, and its `initialize("px.png", …)` call (missing images, never drawn).
- Forward-declared `SnowFall` class and `snowFallObject` (no definition, never used).
- `sideTerrainObject1/2/3` globals and their commented-out creation code.

### Remaining known issue (left as-is)
- `penguinModels[]`, `cameraObj2`, `atmosphericScatteringObject`, and `snowBlizzardObj`
  are never `delete`d in `uninitialize()` (minor leak at exit).

---
---

# Part II: Deep Dive (Graphics Engineer Interview Level)

Line numbers refer to the current [OGL.cpp](OGL.cpp). Everything below was read from the code.
Where something is a design choice, a weakness, or a bug, I say so, because an interviewer
will probe exactly those spots.

## 5. The 60-Second Pitch

> "It's a ~5.7k-line single-translation-unit Win32/OpenGL demo. A Win32 shell creates a
> legacy WGL context and loads GL through GLEW. The 3D scene (a GPU-skinned penguin colony,
> a tessellated procedural terrain, an analytic atmosphere dome and a GPU-driven snowstorm)
> renders into a **2560x1440 offscreen FBO**. A second pass draws that FBO texture onto a
> full-screen quad through a radial **vignette** shader, which is the fade in / fade out
> mechanism. A third pass draws credit-card textures on a quad just in front of it. The
> camera moves along **Bezier curves**, and scene transitions are a small
> state machine driven by the fade values. Audio is a single async `PlaySound`."

## 6. Frame Anatomy (Render Passes)

```mermaid
flowchart LR
    subgraph P1["Pass 1: Offscreen FBO 2560x1440"]
      A["Penguin (skinned)"] --> B["Sky dome (atmosphere)"] --> C["Terrain (tessellated)"] --> D["Crowd penguins (scene >= 1)"] --> E["Snow (points, blended)"]
    end
    subgraph P2["Pass 2: Default framebuffer"]
      F["FBO colour texture on a quad + vignette (MasterScreenClass)"]
    end
    subgraph P3["Pass 3: Default framebuffer"]
      G["Credit / title PNG on a quad, z = -1.999 (TextureScreenClass)"]
    end
    P1 --> P2 --> P3
```

| Pass | Code | Notes |
|------|------|-------|
| Clear + scene | `RenderSceneClass::draw` (~3566) | Binds `fbo`, sets the viewport to the FBO size, clears colour and depth, draws objects in the order above, then unbinds. |
| Composite | `MasterScreenClass::draw` (~4145) | `::resize()` restores the window viewport. The quad is scaled `(1.475, 0.828)` and pushed to `z = -2`. |
| Overlay | `TextureScreenClass::draw` (~4918) | Same quad at `z = -1.999`. Depth test is `GL_LEQUAL`, so it wins the depth test, and blending is enabled globally. |

**Why the quad is 1.475 x 0.828:** the projection is a 45 degree vertical FOV. At distance 2 the visible
half-height is `2 * tan(22.5 deg) = 0.828` and the half-width is `0.828 * (16/9) = 1.472`. The quad
therefore fills a 16:9 screen exactly. It is a hand-tuned replacement for an NDC
full-screen triangle, so it only fills the screen at 16:9.

**Draw order and depth:** the sky sphere is drawn *after* the penguin, with the depth test on,
so correctness relies on the depth buffer, not on painter's order. Snow is drawn last with
`glDepthMask(GL_FALSE)` so translucent particles test against the opaque scene but don't write
depth, which avoids sorting 50,000 points.

## 7. File-by-File (Interview Depth)

### Source and headers
| File | What to say about it |
|------|----------------------|
| **OGL.cpp** | One translation unit that holds the platform layer (WinMain, WndProc, fullscreen), the GL context setup, and every renderer. The classes are defined inline, so a build compiles the whole demo as one file. This is simple, but it kills incremental builds and makes the file hard to review. |
| **OGL.h** | Declares only the *architecture* classes, so that `OGL.rc` can include it (for `MYICON`) and so `OGL.cpp` can forward-reference them. `FBOEffect` is an abstract base (`width, height, fbo, rbo, virtual draw()`). `RenderSceneClass` derives from it so `createFBO()` can fill in any "render-to-texture effect". |
| **OGL.rc** | Resource compile. The only resource now is the icon, which `LoadIcon(hInstance, MAKEINTRESOURCE(MYICON))` retrieves. |
| **vmath.h** | Header-only math from the OpenGL SuperBible. `mat4` is **column-major** (`m[col][row]`), which matches GL. That is why the code passes matrices to `glUniformMatrix4fv(..., GL_FALSE, m)` with no transpose. Assimp matrices are row-major, so `aiMatrix4x4ToMat4` (~1335) transposes explicitly. |
| **stb_image.h** | Single-header decoder. Used for the title cards (`loadSTBTexture`), for embedded GLB textures (`stbi_load_from_memory`), and for the external-texture fallback in `Model`. `STB_IMAGE_IMPLEMENTATION` is defined only in `OGL.cpp`. |
| **Sphere.h / Sphere.lib** | A prebuilt static lib that exports `getSphereVertexData()` (382 verts: 1146 position floats, 1146 normal floats, 764 UV floats, 2280 `unsigned short` indices). Used for the sky dome. |
| **Build.bat** | `cl /c` -> `rc` -> `link`. Libraries are auto-linked by `#pragma comment(lib, ...)`, so the link line stays short. |

### Assets
| File | Role |
|------|------|
| `Penguin.glb` | One glTF binary with 2 meshes, 46 bones, 3 embedded 1024x1024 textures and 8 animations. Loaded **11 times** (see section 11, item 3). |
| `Destiny_Music.wav` | 34 MB PCM soundtrack played by `PlaySoundA(SND_ASYNC | SND_FILENAME)`. |
| 11 `*.png` | Title and credit cards, in `textureIndex` order 0 to 10. |
| `Mushroom.ico` | Window and taskbar icon. |

### DLLs
`assimp-vc143-mt.dll` is the importer. `draco`, `kubazip`, `minizip`, `poly2tri`, `pugixml` and `zlib1` are
its dependencies (mesh compression, zip, polygon triangulation, XML, deflate). Because the build is
the vcpkg `x64-windows` *dynamic* triplet, these must sit next to the exe.

## 8. Platform Layer, Function by Function

| Function | Detail |
|----------|--------|
| `WinMain` (~5042) | Opens `log.txt` (`gFILE` is the global log sink), registers the class, creates an 800x600 centred window, calls `initialize()`, then runs a `PeekMessage` loop. When `gbActive` is true it calls `update()` then `display()`. Delta time comes from `QueryPerformanceCounter` and is clamped to 0.1 s so a debugger pause cannot make animation explode. |
| `WndProc` (~5137) | `WM_SETFOCUS/KILLFOCUS` toggle `gbActive`, so rendering pauses when unfocused. `WM_SIZE` updates `winWidth/winHeight` and calls `resize()`. Keys: **F** fullscreen, **N** next animation, **L** toggle lighting, **W/A/S/D/I/K** fly the camera, **arrows** move the main penguin, **Esc** quit, and **left click logs the camera and penguin position**. That click is a dev tool for authoring Bezier control points. |
| `ToggleFullscreen` (~5278) | Borderless-fullscreen: saves `WINDOWPLACEMENT`, strips `WS_OVERLAPPEDWINDOW`, and `SetWindowPos` to the monitor rectangle. Hides the cursor. |
| `initialize` (~5316) | Fills a `PIXELFORMATDESCRIPTOR` (RGBA8, 32-bit depth, double buffered), `ChoosePixelFormat`, `SetPixelFormat`, `wglCreateContext`, `wglMakeCurrent`, `glewInit`. Then builds models, cameras, effects and screens, and sets global GL state (`GL_DEPTH_TEST`, `GL_LEQUAL`, alpha blending). Return codes -1 to -6 identify which step failed. |
| `resize` (~5580) | Sets the viewport and builds the global projection: `perspective(45, aspect, 0.1, 1000)`. In fullscreen it reads `GetSystemMetrics` instead of `winWidth/Height`. |
| `update` (~5600) | Advances skeletal animation on all 11 penguins using the real delta time. |
| `display` | On the *first* frame only: goes fullscreen, starts the music, sets `startDemo = true`. Then clears, draws `MasterScreenClass` and `TextureScreenClass`, and calls `SwapBuffers`. |
| `uninitialize` (~5642) | Frees the main penguin, terrain, camera and screens, then tears down WGL (`wglMakeCurrent(NULL,NULL)`, `wglDeleteContext`, `ReleaseDC`). |

**Context creation note:** it uses plain `wglCreateContext`, not
`wglCreateContextAttribsARB`. You get a *compatibility* context at the driver's highest version.
That is why `#version 460 core` shaders work, and also why legacy calls such as
`glEnable(GL_TEXTURE_2D)` and `GL_POINT_SPRITE` don't error. An interviewer may ask how to
move to a true core profile; that needs a dummy context to load the WGL extension first.

## 9. Renderer Classes, Function by Function

### 9.1 `GenericBezier` (camera rails), ~163
- **Math:** an *n*-control-point Bezier of degree *n-1*:
  `B(u) = sum_i C(n-1,i) * u^i * (1-u)^(n-1-i) * P_i`. `pascal_row()` builds the binomial
  coefficients incrementally (`c_i = c_{i-1} * (n-i) / i`), and `power()` is a naive loop.
- **`Init(controlPoints&&, N)`:** takes the control-point vector by move, precomputes **N samples**
  (800 for the intro, 1200 for the colony scene) into `curvePoints`, and uploads them to a VBO
  so the curve can be drawn as a `GL_LINE_STRIP` debug overlay. It builds a tiny colour shader of its own.
- **`getCurrentPoint(x,y,z)`:** returns the sample at `currentIndex` and then advances by one.
  **The camera advances one sample per frame, not per second.** That is a trade-off:
  deterministic path (no per-frame math), but speed is tied to frame rate.
- **`isCurveEnd()`:** the scene state machine uses it as a trigger.
- *Complexity:* O(N*n) at init, O(1) per frame. Fine for 7 control points; for larger *n*
  you'd switch to de Casteljau for numerical stability, since the binomial/power form loses precision.

### 9.2 `Model` (skeletal mesh), ~576
This is the most interview-relevant class.

**Data model (`~516`):**
`MeshData` (VAO, 6 VBOs, EBO), `BoneInfo` (name, inverse-bind `offsetMatrix`, index),
`NodeData` (recursive node tree with local transform), `AnimationChannel` (per-bone key arrays for position,
rotation as quaternion, scale), `Animation` (duration in ticks, ticks/second, channels).

**`initialize()` (~623):** compiles the model shader, with attribute locations bound explicitly
(`glBindAttribLocation`) to the shared enum (position 0, normal 1, uv 2, tangent 3, boneIds 4,
boneWeights 5). It caches every uniform location. This is **one program per Model instance**, so 11
identical programs exist (a waste; see section 11).

**Vertex shader, GPU skinning:**
```glsl
for i in 0..3:                       // up to 4 influences per vertex
    M = uBoneMatrices[aBoneIds[i]]
    pos    += M * vec4(aPosition,1) * aBoneWeights[i]
    normal += mat3(M) * aNormal      * aBoneWeights[i]
final = (totalWeight > 0.01) ? skinned : bind-pose
```
- Linear Blend Skinning (LBS). Known artefact: "candy-wrapper" collapse on large twists, the
  classic reason studios move to dual-quaternion skinning.
- The normal uses `mat3(M)`, not inverse-transpose. That is only correct for rotation plus
  uniform scale in the bone matrices, which holds for a penguin rig.
- `uBoneMatrices[200]` = 200 x 16 floats = 12.8 KB of default-block uniforms. A UBO or SSBO
  would be the scalable choice.
- Bone IDs are fed with `glVertexAttribIPointer` (integer attribute), which is required so IDs
  are not converted to float.

**`loadModel(path)` (~852):**
1. Assimp import flags: `Triangulate | GenNormals | JoinIdenticalVertices | OptimizeMeshes |
   ImproveCacheLocality | GenUVCoords | CalcTangentSpace | TransformUVCoords | LimitBoneWeights`.
   `LimitBoneWeights` caps influences at 4, matching the `ivec4/vec4` layout. `ImproveCacheLocality`
   reorders indices for the post-transform vertex cache.
2. `processNode` copies the node tree. `globalInverseTransform = inverse(rootNode.transform)`.
3. Per mesh it flattens attributes into `std::vector<float>`. V is flipped (`1 - v`) to
   match GL's bottom-left origin. The first four influences per vertex are stored, and then the
   weights are **renormalised to sum to 1**.
4. Uploads to a VAO with a `GL_STATIC_DRAW` VBO per attribute (separate buffers, not interleaved:
   simpler but less cache friendly) plus an `EBO` (`GL_UNSIGNED_INT`).
5. Calls `loadTexturesFromMaterials` and `processAnimations`.

**`loadTexturesFromMaterials` (~1548):** pre-decodes all embedded textures (compressed ones go
through `stbi_load_from_memory`, uncompressed ones are uploaded as `GL_BGRA`). It builds mipmaps
with `GL_LINEAR_MIPMAP_LINEAR`. Then, per material, it scans properties for `tex.file`; a
path starting with `*N` means "embedded texture N". It has a fallback chain: embedded[i] -> material 0 -> 1x1 white texture. The log
shows the penguin material resolves to embedded texture 0.

**`update(dt)` (~1070):** `animationTime += dt * speed * ticksPerSecond`, wrapped with `fmodf`. Then it
**always** rebuilds the bone palette, even when not animating (the comment explains why: an identity
palette places skinned vertices in the wrong space and causes a visible pop when an animation starts).

**`updateBoneTransforms(node, parent)` (~1454), the core of skeletal animation:**
```
local  = node.bindPoseTransform
if an animation channel targets this node:
    T = lerp(positionKeys, t)        // interpolateVec3
    R = slerp(rotationKeys, t)       // interpolateQuat -> matrix
    S = lerp(scalingKeys, t)
    local = T * R * S
global = parentGlobal * local
if node is a bone:
    boneMatrix[i] = globalInverse * global * bone.offsetMatrix
recurse into children with `global`
```
`offsetMatrix` is the inverse bind pose: it takes a vertex from mesh space into the bone's local
space; `global` then moves it to the animated pose. That product is the palette entry.

**`interpolateQuat` (~1429):** SLERP with the three standard details: flip `q2` when `dot < 0`
(shortest arc), fall back to **NLERP when `dot > 0.9995`** (avoids `sin(theta) -> 0`
division), and the quaternion is stored as `vec4(x,y,z,w)`. The quaternion-to-matrix conversion is written out in full.
Keyframe lookup is a **linear scan** (O(keys)); a binary search or cached last index would be
the improvement.

**`draw(...)` (~1115):** builds `M = T * Rz * Ry * Rx * S`, a view from `lookat`, and the normal
matrix as the **cofactor / determinant inverse-transpose** of the upper 3x3 (written by hand so it is
correct under non-uniform scale). Uploads bone matrices (`GL_FALSE`, because vmath is already
column-major), draws each mesh with its material texture bound to unit 0.

**Fragment shader:** if `uLightEnabled` is false (the default; **L** toggles it) it outputs the
raw albedo. Otherwise: Phong with `reflect(-L, N)` (the Blinn-Phong half-vector appears in the
terrain, not here), with ambient, diffuse and specular terms.

`playAnimation(i)` resets time and starts the clip. Animation indices (from the log):
0 Bray, 1 Idle, 2 Swim, 3 Preen, 4 Shake, 5 Sit, 6 Sleep, 7 Walk.

### 9.3 `AtmosphericScattering` (sky), ~1748
- **Geometry:** the library sphere, scaled by 700 and centred at the origin. The vertex shader negates the
  normal because we look at it from the inside.
- **Shading model (fragment shader):** an *analytic single-scattering approximation*, not a ray
  march. It evaluates:
  - **Rayleigh** phase `3/(16 pi) * (1 + cos^2)` with `betaR = (5.8, 13.5, 33.1)e-6` (blue scatters most).
  - **Mie** phase (Cornette-Shanks form of Henyey-Greenstein) with `g = 0.74`, strongly forward scattering.
  - Density falloff `exp(-h/H)` with scale heights `Hr = 8200 m`, `Hm = 1200 m`, using
    the *fragment's height on the dome* as `h`. This is an artistic shortcut: a physical model
    would integrate optical depth along the view ray.
  - Art-directed layers on top: dawn-to-noon tint (`mix` by `polarT = smoothstep(sunElevation)`),
    horizon glow, zenith blue, an "ice shelf" band, a polar whiteout term, a sun disc and core with
    `smoothstep`, a corona (`pow(c, 9)`), and a **22 degree ice halo** (`exp(-|c - cos 22 deg| * 210)`),
    which is the real optical halo from hexagonal ice crystals.
  - **Tone mapping:** `1 - exp(-x * exposure * 0.46)`, then Reinhard `x/(x+1)`, then gamma `1/2.2`.
    Gamma is applied manually in the shader because the FBO is not sRGB.
- **`update()`:** `sunAngle += 0.01` degrees per frame. The sun orbits on `(0.5, R sin a, -R cos a)`. It
  starts on the horizon, so the demo plays as a slow sunrise. The sun position is only used as a
  *direction* (`normalize(uSunPos - fragPos)`).
- **Quirks:** the dome is centred at the origin, not on the camera, so there is slight parallax. At
  radius 700 with a 1000 far plane it stays inside the frustum. It also sanitises the
  library's sphere normals on the CPU (re-normalises, repairs NaN/inf). `uObjectType` is queried but not
  declared in the shader, so its location is -1 and `glUniform1i(-1, ...)` is a silent no-op.

### 9.4 `Terrain` (tessellated height field), ~2305
**CPU side: procedural heightmap** (`GenerateAntarcticHeightmap`, ~2387), 1024x1024, one byte per texel:
- `NoiseInit` seeds a 256-entry permutation and value table (`srand(42)`, so it is deterministic).
- `VN` is **value noise** with the **quintic fade** `6t^5 - 15t^4 + 10t^3` (C2-continuous, no grid artefacts
  in the derivative). `fBm` sums octaves with gain 0.5 and lacunarity 2. `warpedFBm` is **domain
  warping** (feeding fBm back into its own coordinates) for organic shapes.
- The final height blends: broad base (warped fBm, 5 octaves) + **ridged** noise (`1 - |2n - 1|`, cubed, to sharpen
  spines) masked by a radial "coastal shelf" (`smoothstep`), + fine sastrugi detail. It is normalised to
  0..1, remapped with `smoothstep` and `pow(h, 0.75)` to lift mid-tones, and uploaded as `GL_R8` with mipmaps.
- This is generated at start-up (about 1M samples with several fBm calls each), which costs start-up time.
  The old `height_map.png` loader is left commented out.

**GPU side: vertex -> tessellation control -> tessellation evaluation -> fragment.**
- **Mesh:** 256 x 256 = **65,536 quad patches**, each 20 units, 4 control points, **no index buffer**
  (`GL_PATCHES`, `glPatchParameteri(GL_PATCH_VERTICES, 4)`). The world span is 5120 units; the model matrix scales by 0.1.
- **VS:** a pass-through.
- **TCS (~2496):** per-patch **distance-based LOD**. It computes each *edge midpoint's* distance to the
  camera and maps it with `mix(uTessMaxLevel, 2, clamp((d-40)/560, 0, 1))` (max 16, min 2). Outer levels
  come from the shared edge midpoints, so two patches that share an edge compute the *same* level, which is what
  makes the LOD **crack-free**. The inner level is the max of the outers.
- **TES (~2564):** `layout(quads, fractional_even_spacing, ccw)`. It bilinearly interpolates the patch
  corners, converts `xz` to UV (`/5120 + 0.5`), samples the height texture with a **9-tap weighted blur**
  (a cheap Gaussian) to remove 8-bit stair-stepping, applies `pow(h, 0.75) * 300`, and displaces `y`.
  **Normals** come from **central differences** on four more taps (`N = normalize(hL - hR, 25, hD - hU)`).
  It also outputs `slope = 1 - N.y`, fog factors and the eye-space position.
- **FS (~2677):** biome mixing driven by height and slope: rock on steep slopes (`rockMask`), ice shelf where it
  is flat *and* low, deep-ice crevices, snow caps above 180 units. Lighting is **Blinn-Phong** with shininess
  mixed between 6 and 280 by "flatness" (so flat snow gets a sharp glint), a **hemisphere ambient**
  (sky/ground colours by `N.y`), a blue Rayleigh-style shadow tint, a **Fresnel** rim (`pow(1 - V.N, 5)`), and
  hash-based **sastrugi sparkle**.
- **Quirk worth knowing:** the TCS compares the camera's *world* position with the patch's
  *object-space* position, but the model matrix scales by 0.1. The LOD distances (40 and 600) are
  therefore effectively 10x too large in world units, so most of the terrain stays at high tessellation. It looks
  fine but costs GPU time; fix it by transforming patch positions to world space first.

### 9.5 `SnowBlizzard` (GPU particle system), ~3116
- **50,000 particles. The VBO holds only static random seeds** in [-1,1]^3, uploaded once. *All
  motion is computed in the vertex shader as a closed-form function of `uTime`.* There is no CPU
  update, no transform feedback, and no ping-pong buffer, which is why it is cheap and stateless.
- **Per-particle variation** comes from `hash(seed)`: fall speed 15 to 35, drift angle 0 to 45 degrees
  (`x -= distance * tan(angle)`), launch delay 0 to 4 s (so flakes don't fall as one sheet),
  and size.
- **Infinite volume trick:** positions are wrapped with `mod` inside a 300 x 200 x 300 box and then
  **offset by the camera position**. The box follows the camera, so snow is always around the viewer
  without simulating a huge world.
- **Look:** distance fade (`nearFade`, `farFade`), `gl_PointSize` with perspective attenuation
  (`60 / d`, clamped 1.5 to 20), and a fragment shader that **discards outside a circle**
  (`dot(uv,uv) > 1`) and adds a Gaussian core (`exp(-12 r^2)`) for a soft flake.
- **State:** `snowStarted` gates drawing. `update()` ramps `currentSpeed` 0 -> 1 with a
  **smoothstep ease-in**, and `snowTime += 0.016 * currentSpeed` (frame-based, again).
- **Quirks:** `uWindDir` is declared but never read in the shader, so the optimiser drops it and the
  location is -1. Wind is therefore *only* the fixed drift angle. Draws with
  `GL_PROGRAM_POINT_SIZE`; `GL_POINT_SPRITE` is legacy and unnecessary in a core-style pipeline.

### 9.6 `FBOEffect`, `RenderSceneClass`, `createFBO`
- `createFBO(effect, W, H)` (~5478): checks `GL_MAX_RENDERBUFFER_SIZE`, creates the FBO, a
  `GL_RGB` colour texture (`GL_LINEAR`, `CLAMP_TO_EDGE`), a **16-bit depth renderbuffer**, attaches
  both, and validates with `glCheckFramebufferStatus`. It returns the colour texture ID.
- `RenderSceneClass::draw` renders the scene (section 6). `RenderSceneClass::update` is the **camera director**:
  scene 0 raises the camera in z to 309, then follows `cameraObj`; scene 1 waits 100 frames, starts the snow
  and follows `cameraObj2`.

### 9.7 `MasterScreenClass`: composite and director, ~3656
- Owns the composite shader (quad plus vignette) and creates the FBO at `initialize()` (2560x1440).
- **Vignette shader:** `d = length(uv - 0.5)`; `v = smoothstep(Radius, Radius - Softness, d)`;
  `rgb *= v`. With `Softness = 1`, **`Radius` 0 -> 1 acts as an "iris": black -> full image**.
  Every fade in the demo is just animating `vignetteRadius` up or down.
- **`update()` is the scene state machine** (`sceneNumber` 0 to 3, `fadeFlag` 0 = fading in,
  1 = playing): iris in -> play -> when the cards allow it, iris out -> on reaching 0 it
  **teleports the camera, repositions every penguin and starts new animations**, then
  `sceneNumber++`. Scene 2 moves the crowd with `translation.x += 0.004` per frame; when the last penguin passes
  x = -110 the main penguin runs Sit -> Bray -> Walk, and the final card sets `endDemo`, which triggers
  the last slow iris (`-= 0.005`) to scene 3 (black).

### 9.8 `TextureScreenClass`: title and credit cards, ~4192
- Loads 11 PNGs with `loadSTBTexture` and draws the current one.
- `update()` is a second, interleaved state machine keyed on `textureIndex`
  (0 Logo, 1 Title, 2/3 Members, 4 GL, 5 Music, 6 References, 7 Special Thanks, 8 Guidance, 9 Ignited By,
  10 Thank You). Each card does: iris in -> hold for N frames (100 or 450) -> iris out -> next card.
  The two machines **synchronise through shared globals** (`masterScreenClassObj->sceneNumber`,
  `showTitle`, `textureIndex == 2`, `mainPenguinModel->translation.z < 235`), so scene
  transitions depend on card timing and the other way round.

### 9.9 `loadSTBTexture`, ~5531
Decodes with `STBI_rgb_alpha` (always 4 channels), creates the texture with `GL_LINEAR` min and
`GL_NEAREST` mag filters, and uploads. No mipmaps (the cards are drawn near 1:1).
**Bug:** it chooses `GL_RGB` or `GL_RGBA` from `bitDepth`, which stb reports as the *file's original*
channel count. For a 3-channel PNG, 4-channel data is uploaded as `GL_RGB`, which would skew the image.
It works today only because the PNGs have alpha. Fix: always upload as `GL_RGBA`.

## 10. Math Cheat Sheet

| Topic | Formula / idea | Where |
|-------|----------------|-------|
| Bezier | `B(u) = sum C(n-1,i) u^i (1-u)^(n-1-i) P_i` | `GenericBezier::generateBezier` |
| Skinning | `v' = sum_i w_i * (G^-1_root * G_bone * Offset_bone) * v`, `sum w_i = 1` | Model VS and `updateBoneTransforms` |
| Quaternion to matrix | `1-2(yy+zz), 2(xy+wz), 2(xz-wy)` ... (column-major) | `updateBoneTransforms` |
| SLERP | `sin((1-t)th)/sin(th) * q1 + sin(t th)/sin(th) * q2`, NLERP if `dot > 0.9995` | `interpolateQuat` |
| Normal matrix | `(M3x3)^-T = adj(M3x3)^T / det` | `Model::draw` |
| Rayleigh / Mie | `3/(16pi)(1+c^2)`; Cornette-Shanks with `g = 0.74` | Sky FS |
| Tone map | `1 - exp(-kx)`, then `x/(1+x)`, then `x^(1/2.2)` | Sky FS |
| Value noise | quintic fade `6t^5 - 15t^4 + 10t^3`, bilinear in the lattice | `Terrain::VN` |
| fBm | `sum a^k * noise(f^k p)`, `a = 0.5`, `f = 2` | `Terrain::fBm` |
| Ridged noise | `(1 - abs(2n - 1))^3` | `GenerateAntarcticHeightmap` |
| Tess LOD | `level = mix(max, 2, clamp((d-40)/560, 0, 1))` per edge midpoint | Terrain TCS |
| Height normal | `normalize(hL - hR, k, hD - hU)` | Terrain TES |
| Fresnel (Schlick-like) | `(1 - V.N)^5` | Terrain FS |
| Vignette | `smoothstep(R, R - S, length(uv - 0.5))` | Screen FS |

## 11. Design Trade-offs and Known Issues (Be Ready to Discuss These)

Ordered roughly from "will bite you" to "polish".

1. **ESC likely crashes on exit.** `VK_ESCAPE` does `fclose(gFILE); gFILE = NULL;`, but then
   `uninitialize()` calls `Model::uninitialize()`, which does `fprintf(gFILE, ...)` on a NULL stream.
   The earlier `log.txt` ends at "Program ended by user." with no "Model::uninitialize()
   complete." line, which is consistent with this. Fix: only close the log in `uninitialize()`.
2. **`createFBO` binds the wrong object as the depth renderbuffer.** It generates `effect->rbo` but then calls
   `glBindRenderbuffer(GL_RENDERBUFFER, effect->fbo)` and `glFramebufferRenderbuffer(..., effect->fbo)`,
   using the *FBO's* name as a renderbuffer name. It only works because a compatibility
   context creates the name on bind. It should use `rbo`. Also, `~RenderSceneClass` zeroes `fbo/rbo`
   *before* the delete checks, so nothing is freed.
3. **Eleven copies of the same model.** Each `Model` re-imports `Penguin.glb` and compiles its own shader
   program. Better: load once into a shared mesh/skeleton/texture resource, keep only per-instance pose
   and transform, and ideally **GPU-instance** the crowd with the bone palette in an SSBO or texture.
4. **16-bit depth with near 0.1 / far 1000.** `GL_DEPTH_COMPONENT16` on a 1000:1 range has poor precision and
   risks z-fighting. Use `GL_DEPTH_COMPONENT24/32F` (a reversed-Z with a float depth buffer would be best).
5. **Frame-rate-dependent timing.** Bezier camera steps, snow time, sun angle, vignette fades and
   crowd walking all advance **per frame**; only skeletal animation uses `gDeltaTime`. Audio is a single async
   `PlaySound` started on frame 0, so sync assumes a locked ~60 fps (vsync). Fix: scale everything by
   `gDeltaTime`, and drive the timeline from the audio clock or a master timeline.
6. **No MSAA and no mipmaps/anisotropy on the offscreen target.** The 2560x1440 FBO is later sampled
   by a quad and downscaled with `GL_LINEAR`, which aliases. Options: a multisampled FBO with
   `glBlitFramebuffer` resolve, or render at native resolution.
7. **Terrain LOD space mismatch** (section 9.4): distances compared in the wrong space.
8. **Linear keyframe search and per-frame CPU bone recursion** for 11 models. Fine at this
   scale; at crowd scale, cache key indices and move to GPU/compute.
9. **LBS artefacts** and `mat3(bone)` normals: acceptable for a penguin; mention dual-quaternion skinning.
10. **Legacy context:** `wglCreateContext` and legacy enums. Move to
    `wglCreateContextAttribsARB` with a core profile for portability and driver validation.
11. **Memory leaks at exit:** `penguinModels[]`, `cameraObj2`, `atmosphericScatteringObject`,
    `snowBlizzardObj` are not freed (harmless at process exit, but not clean).
12. **Single 5.7k-line TU:** split per class (`Model.cpp`, `Terrain.cpp`, ...), pull shaders
    out into `.glsl` files (they're inline string literals now, which hurts editing and hot reload).
13. **Hard-coded transforms.** Penguin positions are literals, with lots of per-index repetition
    (`penguinModels[0..9]` blocks). A small data table or scene file would remove ~150 lines.

## 12. Likely Interview Questions (with Answers)

**Q1. Why render to an FBO instead of straight to the window?**
It decouples scene resolution from window size (fixed 2560x1440), and it makes full-screen effects
cheap: here, the vignette/iris fade is one textured quad whose shader multiplies colour. The same
texture could feed bloom, colour grading or temporal AA later.

**Q2. Walk me through how a skinned vertex ends up on screen.**
CPU: `update(dt)` advances the clip time and walks the node tree, interpolating T (lerp), R (slerp) and
S (lerp), composing `parent * T * R * S`, and writing `globalInverse * global * offset` into the
palette for each bone. GPU: the vertex shader blends up to four palette matrices by weight, applies the
model, view and projection matrices, and passes the (skinned) normal and UV on to the fragment shader.

**Q3. Why are bone IDs uploaded with `glVertexAttribIPointer`?**
They are integers used as array indices. The non-I variant converts to float, and indexing with a float-rounded
value is unsafe/imprecise. The I-variant keeps them as true `ivec4`.

**Q4. How does your terrain LOD avoid cracks?**
Tessellation levels are computed *per edge* from the **edge midpoint's** distance to the camera.
Neighbouring patches share an edge and therefore compute identical outer levels. The inner level takes
the max of the four. With `fractional_even_spacing`, level changes also blend smoothly.

**Q5. Why tessellation + a heightmap instead of a static mesh?**
Detail where it matters: high tessellation near the camera and low far away, with no index buffer or
precomputed LOD meshes. Displacement happens in the TES from a single `R8` texture, so memory is small
(1 MB heightmap + 65k patch corner positions).

**Q6. How do you shade the terrain without texture assets?**
Everything is procedural from two signals, **height** and **slope** (from the normal). Masks built with
`smoothstep` blend ice, snow, rock and crevice colours. The look comes from lighting terms: Blinn-Phong
with roughness driven by flatness, hemisphere ambient, Fresnel rim and hash sparkle.

**Q7. Is the sky physically based?**
Partly. It uses real Rayleigh and Mie coefficients and phase functions, and a real 22 degree ice halo,
but optical depth is faked from the dome height instead of integrated along the ray, and then it
is art-directed. A full model would ray-march the atmosphere or use precomputed transmittance and
multiple-scattering LUTs (Bruneton, or Hillaire's real-time version).

**Q8. How does the snow scale to 50k particles with no CPU cost?**
Motion is an analytic function of time, evaluated in the vertex shader from a static seed buffer.
Wrapping the position with `mod` inside a camera-following box means a finite particle count covers
an unbounded space. Particles are depth-tested but not depth-written, to avoid sorting.

**Q9. What would you change first?**
(1) Fix the ESC crash and the renderbuffer binding, (2) move all timing to delta time with a master
timeline synced to audio, (3) share model GPU resources and instance the crowd, (4) raise depth
precision (24-bit or reversed-Z 32F) and add MSAA, (5) split the file and externalise shaders.

**Q10. How is column-major vs row-major handled?**
`vmath::mat4` is column-major like GL, so uniforms upload with `transpose = GL_FALSE`. Assimp is
row-major, so `aiMatrix4x4ToMat4` copies `a1,b1,c1,d1` into column 0 and so on (an explicit transpose at the import boundary).

**Q11. Why does the intro "pop" if the bone palette is left as identity?**
Skinned vertices are stored in mesh/bind space. With identity bone matrices the shader would
place them in the wrong space, so the model snaps when the first animation starts. The fix in the code
is to always rebuild the palette from the bind pose when idle.

**Q12. How are scenes sequenced?**
Two cooperating state machines (`MasterScreenClass::sceneNumber/fadeFlag` and
`TextureScreenClass::textureIndex/fadeFlag`) driven by fade values, timers and `isCurveEnd()`.
It is easy to follow, but the machines are coupled through globals; a data-driven timeline with
keyframed events would be more robust and easier to retime to the music.

## 13. Architecture Pattern: Standalone Units + a Director Layer

The demo is built in a **component style**: every on-screen thing is its own class that knows
*how* to render itself, and a separate layer decides *when* and *where* it appears.

### 13.1 Standalone units (each owns its own GPU state)

| Class | What it owns |
|-------|--------------|
| `Model` | Shader program, VAO/VBOs/EBO, material textures, skeleton, animation clips. One instance = one model; the demo creates 11 (main penguin + 10 crowd). |
| `Terrain` | Heightmap texture, tessellation shader stages, patch-grid VBO. |
| `AtmosphericScattering` | Sky shader, sphere mesh, sun position and its movement. |
| `SnowBlizzard` | Particle seed VBO, shader, ramp-up timer. |
| `GenericBezier` | Control points and precomputed curve samples (a camera *path*, not a camera). |

They share an **informal convention** (no common base class): `initialize()` builds the
resources, `draw(projection, eye, target, up)` renders, `uninitialize()` frees them. Any of them could be
lifted into another project on its own.

### 13.2 What is *not* standalone

1. **The camera is not an object.** It is three globals: `gCameraEye`, `gCameraTarget`,
   `gCameraUp`. Every `draw()` receives them as parameters. `GenericBezier` only hands out path
   points; `RenderSceneClass::update()` copies each point into `gCameraEye`.
2. **The units share a few globals:** `gFILE` (log), `MAX_BONES`, and the attribute-location enum.
3. **Time is handled inconsistently.** The sky and snow call their own `update()` inside
   `draw()`. `Model::update(dt)` is called from the global `update()`. The Bezier camera advances in
   `RenderSceneClass::update()`.
4. **Units are controlled from outside** through public members and methods:
   `translation`, `rotation`, `playAnimation(i)`, `snowStarted`, `getCurrentPoint()`. That is what
   lets the director drive them.

### 13.3 The director layer is several classes, not one "main class"

| Class | Directing role |
|-------|----------------|
| `RenderSceneClass` | Draws all 3D units into the FBO and moves the camera along the Bezier paths. |
| `MasterScreenClass` | The scene state machine (`sceneNumber` 0 to 3): repositions penguins, starts animations, resets the camera, fades with the vignette. |
| `TextureScreenClass` | The title/credit sequence (`textureIndex` 0 to 10). |
| `WinMain` / `display` | Only the loop: `update()`, `display()`, `SwapBuffers`. The story is not in here. |

`MasterScreenClass` and `TextureScreenClass` read each other's state through globals
(`sceneNumber`, `textureIndex`, `showTitle`), so the two sequences are coupled.

```
Standalone units  (Model x11, Terrain, Sky, Snow, Bezier path)
        |  expose controls: translation, playAnimation(), snowStarted, getCurrentPoint()
        v
Director classes  (RenderSceneClass / MasterScreenClass / TextureScreenClass)
        |  decide when each thing happens, move the camera, fade in and out
        v
WinMain loop      (update -> display -> SwapBuffers)
```

### 13.4 How to describe it in an interview

> "Each object is a self-contained render component with its own shaders, buffers and animation
> state. A thin director layer sequences them: it moves the camera along Bezier rails, triggers
> animations, and uses the vignette as a fade. The drawback is that the director is coupled to the
> units through globals. The natural next step is a shared `IRenderable { init, update, draw, shutdown }`
> interface, a scene-owned camera object, and a keyframed timeline in place of the two state machines."


