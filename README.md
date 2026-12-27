# Dolphin Emulator 2612 — GameCube & Wii Desktop Runtime Suite

**Dolphin-Emulator** (`2612`, holiday milestone) bundles a **C++20** graphics-backend and JIT-cache configuration kit alongside **Dolphin Emulator 2612** for x64 desktops. Built for stable 60 FPS GameCube and Wii playback across Vulkan, Direct3D 12, and OpenGL with low-stutter shader pipelines and NetPlay session presets.

<img width="256" height="256" alt="images1" src="https://github.com/user-attachments/assets/5e0ff664-6e18-4061-bbe8-9ef805fb4cc5" />
<img width="1920" height="1032" alt="images2" src="https://github.com/user-attachments/assets/fb260db2-704e-46a4-aaf5-ecc5b98ee3d4" />
<img width="1200" height="600" alt="images7" src="https://github.com/user-attachments/assets/fc1e3f95-04fc-4eef-b26b-4f1daea4ce24" />

## Dolphin 2612 Milestone Highlights

- **Reduced JIT Stutter**: Streamlined CPU block cache invalidation and dual-core frame pacing across heavy Wii titles.
- **Vulkan & Adreno Color Accuracy**: Incorporates the 2612 color-format and EFB copy fixes alongside asynchronous Ubershader compilation.
- **RetroAchievements & Split GBA Audio**: Supports RetroAchievements notification sound cues and secondary audio routing for linked Game Boy Advance titles.
- **NetPlay & Controller Profiles**: Pre-tuned GameCube adapter polling, Wii Remote DSU motion input, and deterministic NetPlay sync checks.
<img width="840" height="530" alt="images3" src="https://github.com/user-attachments/assets/38e38759-b9ff-4141-8b70-3d42d5520ffd" />
Ъ
<img width="1500" height="844" alt="images6" src="https://github.com/user-attachments/assets/cc8062e1-4278-4085-90d7-2f9cefd8006b" />

## C++20 Profile Builder Setup

Build the companion diagnostics binary using CMake 3.24+ and a C++20 compiler (MSVC 2022 or Clang 17):
<img width="1500" height="844" alt="images4" src="https://github.com/user-attachments/assets/ca127cbd-6955-4f06-98f3-92c7f1a7695f" />

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/dolphin_profile --backend vulkan --xfb-osd --gba-split-audio
```

Use `--emit-ini` to output a clean `GFX.ini` snippet tailored to 1440p/4K internal resolution scaling without touching existing saves.
<img width="1500" height="844" alt="images5" src="https://github.com/user-attachments/assets/18f2124a-570f-4ef0-9f14-310c6b8dd836" />
