# melonDS DS for Android with OpenGL ES (游典)

This branch (`youdian-gles`) builds melonDS DS as an Android libretro core whose OpenGL renderer runs on
OpenGL ES 3.2, so 3D can be drawn by the phone's or handheld's GPU at a higher internal resolution.
It is the NDS core 游典 (youdian.games) downloads as `melondsgl_libretro_android.so`.

Changes, here and in [dukewan/melonDS `youdian-gles`](https://github.com/dukewan/melonDS/tree/youdian-gles):

- melonDS DS asks the frontend for an OpenGL ES 3.2 context; its screen shaders are GLSL ES (`src/libretro/glsl/es`).
- melonDS's shaders as GLSL ES 3.20 (`src/OpenGL_shaders/es`), converted by `tools/convert_gles.py`
  (glslang to SPIR-V, SPIRV-Cross back to GLSL ES); `tools/check_gles.py` validates them.
- 15-bit colours uploaded as `GL_UNSIGNED_SHORT_5_5_5_1` (ES has no `1_5_5_5_REV`), the 3D config
  written with `glBufferSubData`, the 3D polygon attributes as `GL_INT`.

Tested on an AYN Thor (Adreno 740), a Galaxy S21 (Adreno 660) and a GT78 (Mali-G76): 60 fps at 4x.

## Build

Android NDK r27, CMake, Ninja:

```sh
cmake -S . -B build-gles -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24 -DCMAKE_BUILD_TYPE=Release \
  -DENABLE_OPENGL=ON -DOPENGL_PROFILE=OpenGLES3 -DMELONDS_GLES=ON
cmake --build build-gles
```

游典's builds are made against dukewan/melonDS youdian-gles at the commit below (the App names a build by this
repository's commit, so a melonDS change gets a line here):

- melonDS 636693f2 (2026-12-13): the save type of ROMs whose game code isn't in melonDS's list (Pokémon Black /
  White hacks and translations with a code of their own couldn't save: 8 KB given for their 512 KB).
- melonDS 74b07dba (2026-12-06): GL 3D on Android without seams, swirled textures or lines at quads' edges; with
  22fcaa16 (capture flags zeroed: a hang in retro_load_game).
- melonDS c05752b8 (2026-12-06): a frame the frontend won't show (video off) isn't drawn by the software renderer,
  except with display capture; with e6b9c2b6 (NDS::Current a plain global on Android). Small-core CPUs (RK3568):
  NDS 心金 61 % → 69 % with 游典's 跟不上时隔帧.

Licensed GPL-3.0, as melonDS and melonDS DS are.
