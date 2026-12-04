# Study notes: snow and atmospheric scattering in Destiny

Destiny is a group project. These are my notes on how its sky and snow work, based on reading the code in [OGL.cpp](OGL.cpp) (classes `AtmosphericScattering` and `SnowBlizzard`).

## Sky and atmospheric scattering

**Idea.** Sunlight scatters off the atmosphere. *Rayleigh* scattering (air molecules) is much stronger for short wavelengths, which makes the sky blue. *Mie* scattering (larger particles such as ice or haze) is nearly wavelength-independent and strongly forward, which makes the bright glow around the sun.

**How the demo draws it.** A large sphere (scale 700) surrounds the scene. The fragment shader computes a colour for each view direction:

| Step | What the shader does |
|---|---|
| Rayleigh | Coefficients `(5.8e-6, 13.5e-6, 33.1e-6)` for RGB, times the phase function `3/(16π) · (1 + cos²θ)` |
| Mie | Coefficient `1.6e-6`, with a Cornette-Shanks style phase function, `g = 0.74` |
| Density | `exp(-height / H)`, with scale heights of 8200 (Rayleigh) and 1200 (Mie) |
| Art direction | Tints blended by sun elevation, horizon glow, zenith blue, sun disk, corona and a 22° ice halo |
| Output | Exposure tone mapping, then gamma correction (1/2.2) |

**What it simplifies.** It does not ray-march through the atmosphere. Density comes only from the height of the point on the dome, so there is no real optical depth or extinction along the ray. It is a stylised approximation.

## Snow

**Idea.** Draw 50,000 point sprites and animate them entirely on the GPU.

1. At startup, each particle gets a random 3D seed, stored once in a static vertex buffer.
2. The vertex shader computes the position from the seed and the elapsed time: fall speed, sideways drift and a staggered start.
3. `mod()` wraps each flake inside a 300 × 200 × 300 box placed around the camera, so a fixed number of flakes never runs out.
4. Point size shrinks with distance, and alpha fades out very near and very far flakes.
5. The fragment shader uses `gl_PointCoord` to cut each square point into a soft circle.
6. Blending is on and depth writes are off, so flakes are hidden by solid objects but don't block each other. No sorting is done.
7. The snowfall eases in using a smoothstep ramp.

## Limitations I found, and how I would fix them

| Observation | Improvement |
|---|---|
| The snow box moves rigidly with the camera, so moving the camera gives no sense of passing through the flakes | Wrap in world space: `p = mod(flake - camera + half, box) - half + camera` |
| Ramp and sun movement advance by a fixed step per frame, so speed depends on frame rate. The "4 second" snow ramp takes about 667 frames, roughly 11 s at 60 FPS | Pass real delta time to `update()` |
| The wind direction is set from C++ but the vertex shader never uses it | Add it to the drift calculation |
| Sky optical depth is approximated | Ray-march the atmosphere, or use precomputed transmittance lookup tables |
| `uExposure` location is looked up every frame | Look it up once at initialisation |

## Questions I should be able to answer

- Why is the sky blue, and why are sunsets red? Which of these does this shader model physically, and which is tinted by hand?
- What does the `g` parameter in the Mie phase function control?
- Why animate particles in the vertex shader instead of updating a buffer from the CPU?
- Why disable depth writes for transparent particles, and what artefacts can remain?
- When would you move from this approach to compute shaders or transform feedback?

## Further reading

- Nishita et al., *Display of the Earth Taking into Account Atmospheric Scattering* (1993)
- Bruneton and Neyret, *Precomputed Atmospheric Scattering* (2008)
- Hillaire, *A Scalable and Production Ready Sky and Atmosphere Rendering Technique* (2020)
