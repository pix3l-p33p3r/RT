<div align="center">

# RT — Multi-Threaded & Dual-GPU Ray Tracer in C

**42 School Advanced Graphical Project · Physically-Inspired Ray Tracing Engine**

[![Language: C](https://img.shields.io/badge/Language-C11-00599C?style=for-the-badge&logo=c&logoColor=white)](Makefile)
[![Norminette: 100% OK](https://img.shields.io/badge/Norminette-100%25%20OK-2ea44f?style=for-the-badge)](.cursor/rules/norminette.mdc)
[![Valgrind: 0 Leaks](https://img.shields.io/badge/Valgrind-0%20Bytes%20Leaked-2ea44f?style=for-the-badge)](cleanup.c)
[![CPU: 20 Threads](https://img.shields.io/badge/CPU-POSIX%20Pthreads-orange?style=for-the-badge)](Parallel/threads.c)
[![GPU: Dual OpenCL](https://img.shields.io/badge/GPU-Dual%20OpenCL%201.2-76B900?style=for-the-badge&logo=opencl&logoColor=white)](gpu/kernels/trace.cl)

<br />

<img src="images/stereo_soft.png" alt="RT Hero Render — Glass, Mirrors, Checker Floor & Soft Area Shadows" width="760" />

*Live render produced by `./rt` — Snell refraction, 5-bounce chrome reflection, procedural checker & marble, soft area shadows, and progressive anti-aliasing.*

</div>

---

## Highlights

Built from scratch in **42-Norminette-clean C** (evolved from [mini-RT](https://github.com/pix3l-p33p3r/mini-RT)) with **full CPU + Dual-GPU OpenCL parity**, **zero memory leaks**, and **23 ready-to-render `.rt` scenes**:

- **Mandatory Primitives (Analytic Equations):** Plane (`pl`), Sphere (`sp`), Cylinder (`cy`), Cone (`cn`) with translation/rotation transforms & zero-recompute MLX Expose redraw.
- **Extra & Composed Shapes:** Möller–Trumbore Triangles (`tr`), Limited Half-Spheres (`hs`), Limited Disks (`dk`), Native Quadric Paraboloids (`pb`), Sphere-Traced Torus (`to`), and **Negative CSG Subtraction (`ns`)**.
- **Optics & Lighting:** Multi-spot RGB point lights (`L`), **Soft Area Shadows** (jittered spherical light radius), **Parallel Directional Sun (`D`)**, 5-bounce **Recursive Mirror Reflection**, **Snell's Law Refraction + Total Internal Reflection**, **Tinted Transparent Shadows**, and **RGB Chromatic Dispersion** on high-IOR crystal glass.
- **Surfaces & Textures:** Procedural **Checker**, **Stripe**, and **Marble** color disruption, tangent-frame **Bump Mapping**, and built-in **PPM (P6/P3) Image Texture** mapping (`assets/earth_grid.ppm`).
- **Stereoscopic 3D & VR:** Live `V` key toggle between **Mono**, **Red-Cyan Anaglyph 3D**, and **Side-by-Side VR Headset** rendering.
- **Performance:** Lock-free zero-malloc 4×4 transforms across **POSIX pthreads (`nproc` threads)** + **Multi-GPU OpenCL 1.2** compute splitting scanlines proportionally by Compute Units (tested live on **AMD Radeon RX 6500 (16 CU) + Intel UHD Graphics 770 (2 CU)** simultaneously).
- **Live Defence Manipulation:** Real-time `WASD`/`QE` camera fly-through, arrow look, live `G` GPU↔CPU switch, and instant `P` PPM frame export.

---

## Render Gallery

*Every image below is rendered directly by `./rt` / `./rt-gpu` — zero external rendering tools.*

### Realistic Animated Solar System

| ![Solar System — CPU, HD textures](images/solar_system.png) | ![Solar System — Dual-GPU OpenCL, HD textures](images/solar_system_gpu.png) |
| :---: | :---: |
| **CPU** (`./rt-mt scenes/solar_system_hd.rt`) — real planet maps, self-lit Sun, Milky Way sky | **Dual-GPU OpenCL** (`./rt-gpu scenes/solar_system_hd.rt`) — same textures sampled on the GPU |

### Showcase Art & Chromatic Dispersion

| ![Prism Vortex — RGB Chromatic Dispersion](images/prism_vortex.png) | ![Liquid Glass Snowflake — Dual-GPU OpenCL](images/liquid_snowflake.png) |
| :---: | :---: |
| **Prism Vortex** (`scenes/prism_vortex.rt`) — high-IOR RGB dispersion | **Liquid Glass Snowflake** (`scenes/liquid_snowflake.rt`) — 69 crystal elements |

| ![3D Extruded NixOS Logo](images/nixos_logo.png) | ![3D Extruded 42 Logo](images/logo_42.png) |
| :---: | :---: |
| **3D Extruded NixOS Logo** (`scenes/nixos_logo.rt`) — 144 triangles | **3D Extruded 42 Logo** (`scenes/logo_42.rt`) — metallic studio 3/4 view |

### Optics — Reflection, Refraction & Transparent Shadows

| ![Recursive Mirror Reflections](images/mirror_demo.png) | ![Snell Refraction & Tinted Glass Shadows](images/glass_demo.png) |
| :---: | :---: |
| **5-Bounce Mirror Reflection** (`scenes/mirror_demo.rt`) | **Snell Refraction & Emerald Shadows** (`scenes/glass_demo.rt`) |

### Surfaces, Extra Shapes & Negative CSG

| ![Textures, Bump & Procedural Disruption](images/surfaces_demo.png) | ![Torus & Negative CSG Carving](images/csg_torus_demo.png) |
| :---: | :---: |
| **Checker, Marble, Bump & PPM Globe** (`scenes/surfaces_demo.rt`) | **Torus (`to`) + Negative CSG (`ns`)** (`scenes/csg_torus_demo.rt`) |

| ![Disk, Paraboloid & Parallel Sun](images/shapes_demo.png) | ![Red-Cyan Anaglyph 3D & Soft Area Shadows](images/stereo_anaglyph.png) |
| :---: | :---: |
| **Paraboloid (`pb`), Mirror Disk (`dk`) & Sun (`D`)** (`scenes/shapes_demo.rt`) | **Red-Cyan Anaglyph 3D + Soft Shadows** (`RT_STEREO=1 scenes/stereo_soft_demo.rt`) |

### Recreated mini-RT Classics & Subject Scenes (VI.1 – VI.3)

| ![Pokéball — Half-Spheres](images/pokeball.png) | ![Giza Pyramids — Composed Triangles](images/giza.png) | ![7×7 Multi-Spot Grid](images/multi_spots_grid.png) |
| :---: | :---: | :---: |
| **Pokéball** (`scenes/pokeball.rt`) | **Giza Pyramids** (`scenes/giza.rt`) | **7×7 Multi-Spots** (`scenes/multi_spots_grid.rt`) |

| ![Subject Fig VI.1](images/vi1_four_shapes.png) | ![Subject Fig VI.2](images/vi2_other_view.png) | ![Subject Fig VI.3](images/vi3_shadow_mix.png) |
| :---: | :---: | :---: |
| **Fig VI.1** — 4 Basic Shapes | **Fig VI.2** — Alternate Viewpoint | **Fig VI.3** — RGB Shadow Mixing |

---

## Quick Start

### 1. Build & Run (CPU — `make` single-thread, `make mt` multi-thread)

Requires MiniLibX (`-lmlx -lXext -lX11`), `-lm`, `-pthread`, and `-lOpenCL` (OpenCL headers are vendored in `third_party/OpenCL/`).

```bash
git clone git@github.com:pix3l-p33p3r/RT.git
cd RT
make
./rt scenes/stereo_soft_demo.rt
```

Optional environment variables:
- `RT_THREADS=N` — override CPU worker thread count (defaults to all online cores, up to 64)
- `RT_HYBRID=1` — with `./rt-gpu`, the CPU threads render a band of rows alongside both GPUs (GPU+MT)
- `RT_HUD=1` / `RT_FILTER=0..3` — start with the stats HUD visible / a color filter
- `RT_AUDIO=0` — start with the scene music off (`M` turns it on)
- `RT_STEREO=1` / `RT_STEREO=2` — start directly in **Anaglyph 3D** or **Side-by-Side VR**
- `RT_MAX_FRAMES=N` — stop after `N` progressive AA frames and exit cleanly (`0` leaks)
- `RT_EXPORT_PATH=out.ppm` — automatically save final frame to PPM on completion

### 2. Run on Dual-GPU OpenCL (AMD RX 6500 + Intel UHD 770)

A reproducible Nix flake (`flake.nix`) bundles `ocl-icd`, `opencl-headers`, `intel-compute-runtime`, and `mesa.opencl` (pinned to `nixos-24.05` for Linux 5.15 cluster kernels). Launch in one command:

```bash
make gpu && ./rt-gpu scenes/liquid_snowflake.rt
```

Startup output:
```text
[rt] OpenCL multi-GPU ready (2 device(s)):
  - GPU #0: AMD Radeon RX 6500 (radeonsi, navi24, ...) (16 CU) -> rows [0..533)
  - GPU #1: Intel(R) UHD Graphics 770 (2 CU) -> rows [533..600)
```

*(Builds a separate `rt-ocl` binary inside the Nix OpenCL environment so native `./rt` is never overwritten.)*

---

## Live Interactive Controls

| Key | Action |
| :---: | :--- |
| `W` `A` `S` `D` | Move camera forward / left / back / right |
| `Q` / `E` | Move camera up / down |
| `←` `→` `↑` `↓` | Yaw & pitch camera view direction |
| `V` | Cycle **Mono → Red-Cyan Anaglyph 3D → Side-by-Side VR** (see [Stereoscopic 3D & VR](#stereoscopic-3d--vr-v)) |
| `G` | Live toggle **Dual-GPU OpenCL ↔ CPU Pthreads** |
| `K` | Toggle live stats HUD (FPS, frame time, CPU/GPU load, temperature) |
| `F` | Cycle color filter **Off → Sepia → Grayscale → Cartoon** |
| `Space` / `+` / `-` | Pause/resume animation, speed up / slow down (1x–16x) |
| Left-drag | Look around with the camera |
| Right-drag | Move a shape across its plane (orbiting planets take the new orbit radius) |
| `M` | Toggle the scene's 8-bit music on / off |
| `P` | Export current frame to `render_out.ppm` |
| `ESC` / `X` | Clean shutdown (frees all MLX, GPU, texture & matrix memory) |

Run `./rt -h` to print these controls, every environment variable, and every build target.

## Launcher (`./rt` with no arguments)

`make build && ./rt` opens a launcher window: pick a **mode**, set the **options**, pick a **scene**, and press `Enter` (or click the selected row again). The launcher starts the matching binary with your choices.

| Mode | Runs | What renders the frame |
| :--- | :--- | :--- |
| CPU | `./rt` | 1 CPU thread, no OpenCL |
| MT | `./rt-mt` | all CPU cores (`RT_THREADS`) |
| GPU | `./rt-gpu` | both GPUs (OpenCL) |
| GPU+MT | `./rt-gpu` with `RT_HYBRID=1` | both GPUs **and** the CPU threads, each on its own band of rows of the same frame |

Options (any combination with any mode): HUD on/off, stereo (mono / anaglyph / side-by-side), color filter (off / sepia / grayscale / cartoon), audio on/off.

## 8-bit Scene Music (`M`)

Every scene plays its own looping chiptune, synthesized live (no audio files): a pulse-wave lead, a triangle bass and a noise drum, mixed to 8-bit unsigned PCM at 22050 Hz.

| Scenes | Theme |
| :--- | :--- |
| `solar_system`, `orbit_demo`, `milkyway_drift` | Slow A-minor space arpeggio |
| `glass_demo`, `prism_vortex`, `mirror_demo`, `liquid_snowflake`, `stereo_soft_demo` | Bright 12.5%-duty crystal arpeggios |
| `giza` | Hijaz-scale desert melody |
| `pokeball`, `multi_spots_grid` | Fast major-key chiptune |
| `logo_42`, `nixos_logo`, `secret`, `csg_torus_demo` | Driving techno bass and hi-hats |
| everything else | Calm C-major loop |

How it works: at startup `./rt` forks one audio process that renders the music and streams it to the first player it finds (`aplay`, `paplay` or `pw-cat`). `M` toggles it on and off. `RT_AUDIO=0` starts with the music off, and it never starts when `RT_MAX_FRAMES` is set (automated runs). If no player is installed, the renderer keeps running silently. On exit, the audio process is shut down with everything else (Valgrind: 0 bytes in 0 blocks for both processes).

Keys: `Tab` / `Left` / `Right` change column, `Up` / `Down` select, `Space` changes the selected option, `Enter` starts, `Esc` quits.

## Stereoscopic 3D & VR (`V`)

Press `V` to cycle the three camera modes live, or start in one with `RT_STEREO=0|1|2`. Each mode works on the CPU (`./rt`, `./rt-mt`) and on the GPU (`./rt-gpu`).

| Mono (`RT_STEREO=0`) | Red-Cyan Anaglyph (`RT_STEREO=1`) | Side-by-Side VR (`RT_STEREO=2`) |
| :---: | :---: | :---: |
| ![Mono render](images/stereo_off.png) | ![Red-cyan anaglyph render](images/stereo_anaglyph.png) | ![Side-by-side VR render](images/stereo_sbs.png) |
| One camera, the normal view | Wear red-cyan glasses (red over the left eye) | Each half is one eye: VR headset, phone viewer, or parallel viewing |

How it works (`Material/stereo.c`, mirrored in `gpu/kernels/trace.cl`):
- **Two eyes:** the left and right eyes sit `0.18` units to each side of the camera along its right axis.
- **Shared focus:** both eye rays aim at the same point 8 units ahead, so objects at that distance appear on the screen plane, nearer objects pop out, and farther ones sink in.
- **Anaglyph:** every pixel traces both eyes and keeps the left eye's red channel plus the right eye's green and blue. It costs about twice a mono frame.
- **Side-by-side:** the left half of the window renders the left eye and the right half the right eye, each with the full field of view squeezed into half the width. It costs the same as mono.

```bash
RT_STEREO=1 ./rt-mt scenes/stereo_soft_demo.rt   # anaglyph
RT_STEREO=2 ./rt-gpu scenes/stereo_soft_demo.rt  # side-by-side on the GPU
```

## Build Targets

| Command | Output |
| :--- | :--- |
| `make` | `./rt` single-threaded CPU renderer (no OpenCL, no pthreads) |
| `make mt` | `./rt-mt` multi-threaded CPU renderer |
| `make ocl` | `./rt-ocl` OpenCL + pthreads build (inside the Nix devShell) |
| `make gpu` | `./rt-ocl` + `./rt-gpu` dual-GPU launcher |
| `make hd` | Downloads 4k planet / 8k Milky Way maps into `/goinfre/$USER/rt-assets` and links `assets/hd` for `scenes/solar_system_hd.rt` |
| `make build` | `mt` + `ocl` + `gpu` + `hd` in one go (`./rt-mt`, `./rt-ocl`, `./rt-gpu`, HD textures), then `make clean` removes the object files |

## Realistic Solar System

`scenes/solar_system.rt` animates the Sun and eight planets (plus the Moon) on Kepler orbits with real surface maps, a Milky Way sky dome, and a self-lit Sun as the only light. The repository ships 2048×1024 maps. `make hd` fetches higher resolution maps for `scenes/solar_system_hd.rt`, and textures are mip-mapped so distant planets stay clean while close-ups use full detail. The OpenCL path uploads the same textures (all mip levels in one atlas per GPU) and samples them with the same UV mapping and bilinear filter as the CPU.

Planet and sky textures: [Solar System Scope](https://www.solarsystemscope.com/textures/), licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

---

## Scene File Format (`.rt`)

All objects remain backwards-compatible with standard `.rt` scenes and accept optional trailing material tokens:

```text
[mirror [transp [ior [pattern [bump [ppm_path]]]]]]
```
- `mirror` (`0.0–1.0`): recursive reflection weight
- `transp` (`0.0–1.0`): refractive glass transparency
- `ior` (`1.0–3.0`): refractive index (`>= 1.7` activates RGB chromatic dispersion)
- `pattern`: `0` solid · `1` checker · `2` stripe · `3` marble · `4` PPM image texture
- `bump` (`0.0–2.0`): tangent-space normal wave amplitude

| Token | Syntax | Description |
| :---: | :--- | :--- |
| `A` | `A ratio R,G,B` | Ambient light |
| `C` | `C ox,oy,oz lx,ly,lz fov` | Camera position, look-at (`[-1,1]`), horizontal FOV |
| `L` | `L x,y,z intensity R,G,B [radius]` | Point / soft area light (`radius > 0` for soft shadows) |
| `D` | `D dx,dy,dz intensity R,G,B` | Parallel / directional sun light |
| `sp` | `sp cx,cy,cz diam R,G,B [mat...]` | Sphere |
| `pl` | `pl px,py,pz nx,ny,nz R,G,B [mat...]` | Infinite plane |
| `cy` | `cy cx,cy,cz ax,ay,az diam height R,G,B [mat...]` | Capped cylinder |
| `cn` | `cn cx,cy,cz ax,ay,az diam height R,G,B [mat...]` | Capped cone |
| `tr` | `tr x1,y1,z1 x2,y2,z2 x3,y3,z3 R,G,B [mat...]` | Triangle (Möller–Trumbore) |
| `hs` | `hs cx,cy,cz nx,ny,nz diam R,G,B [mat...]` | Clipped half-sphere |
| `dk` | `dk cx,cy,cz nx,ny,nz diam R,G,B [mat...]` | Limited circular disk |
| `pb` | `pb cx,cy,cz ax,ay,az diam height R,G,B [mat...]` | Quadric paraboloid |
| `to` | `to cx,cy,cz nx,ny,nz major_r minor_r R,G,B [mat...]` | Native torus (SDF sphere-traced) |
| `ns` | `ns cx,cy,cz diam` | Negative CSG sphere (carves solid objects) |
| `st` / `et` / `ed` | same as `sp` / `to` / `dk` | Self-lit (emissive) sphere / torus / disk: shows its own color, casts no shadow |
| `ps` | same as `sp` | Lit sphere that casts no shadow (planets without fake giant eclipses) |

Orbit fields after the material tokens: `orbit incl drift ecc node peri phase axis` (angular speed per frame, inclination, drift, eccentricity, node, periapsis, start phase, semi-major axis).

---

## Verification & Quality Gates

Run the complete verification suite (Norminette + 8 math unit tests + all 23 `.rt` scenes):

```bash
./scripts/verify_all_scenes.sh
```

```bash
# Valgrind memory-leak audit (0 bytes in 0 blocks, 0 errors):
RT_MAX_FRAMES=1 RT_THREADS=4 valgrind --leak-check=full ./rt scenes/surfaces_demo.rt
```

See [DEFENCE.md](./DEFENCE.md) for the live peer-evaluation checklist and [TODO.md](./TODO.md) for the full feature roadmap.

---

## Branches & Team

| Branch | Role |
| :--- | :--- |
| `main` | Stable / defence-ready |
| `develop` | Active integration |
| `test` | Pre-promotion test mirror |

Flow: `develop → test → main` (always synced with GitHub).

<div align="center">

Built by [@pix3l-p33p3r](https://github.com/pix3l-p33p3r) & [@0xakhii](https://github.com/0xakhii) · **1337 / 42 Network**

</div>
