# iOS porting map

This document records source paths verified in the repository. It is a dependency map, not a claim that the game can currently build on iOS.

## Priority order (updated 2026-10-12)

**Current milestone: produce a real, launchable iOS app containing the game engine.** Do not spend the next implementation steps on touch UI or Bluetooth controls; keep the existing platform-neutral input work intact for a later milestone.

1. Establish a minimal iOS host and compile a real, deliberately small subset of the engine on the macOS runner. A placeholder app that launches without the engine does not count as completion.
2. Resolve the first compile blockers in dependency order: platform headers and synchronization/types, filesystem/save paths, and the renderer contract.
3. Implement enough Metal-backed rendering and startup to reach an actual engine-owned screen/frame. Do not report an IPA as playable until the engine is linked and its launch path is exercised.
4. Add the Xcode project/scheme and make the workflow fail if it cannot find/build the intended target. Package an unsigned IPA only after a successful archive.
5. Only after that executable milestone, integrate the saved touch controls and GameController/DualSense adapter.

The current workflow generates an Xcode project from `ios/project.yml` with XcodeGen, then archives and packages an unsigned IPA. A successful archive proves only that the current app target builds. It does not prove that the Minecraft runtime is compiled or launched: `ios/project.yml` includes `Vec3.cpp`, `Random.cpp`, `AABB.cpp`, and `CompressedTileStorage.cpp` from the legacy game sources, plus the standalone vertex decoder and quad-triangulation utilities under `ios/renderer/`. The app still draws a separate Swift/Metal cube test scene.

## Verified game entry and runtime

- `Minecraft.Client/Minecraft.cpp` owns the `Minecraft` runtime. It defines the singleton `Minecraft::m_instance`, constructs the runtime in `Minecraft::Minecraft(...)`, and declares the main lifecycle methods `init()`, `run()`, `run_middle()`, `run_end()`, and `tick(...)`.
- The constructor initializes substantial application state, including timer, level, renderer, player, GUI, textures, sound, and synchronization objects. It also calls `InitializeCriticalSection`, so the current implementation assumes a Windows-style synchronization API in at least this path.
- `Minecraft.Client/Windows64/Windows64_App.cpp` defines `CConsoleMinecraftApp app` and a desktop-specific `TemporaryCreateGameStart()`. That function sets game options, resets console storage, fakes a local player join, and launches `CGameNetworkManager::RunNetworkGameThreadProc` through `C4JThread`. It is a diagnostic reference, not a safe iOS entry point.
- The game start path therefore cannot be copied into an iOS app unchanged: it depends on console profile/storage/app services and a network-game thread.
- `Minecraft.Client/TitleScreen.cpp` currently has its main `TitleScreen::render(...)` body inside `#if 0`, so enabling `Minecraft::init()` alone would not produce the normal rendered title screen. The rendering/UI path needs additional work beyond constructing `TitleScreen`.

## Newly verified client renderer and platform-header dependencies

- `Minecraft.World/stdafx.h` already has an `IOS_PORT` branch that includes `ios/platform/IOSWorldPreamble.h`. The client precompiled header does not have a corresponding Apple branch.
- With `IOS_PORT` defined, `Minecraft.Client/stdafx.h` currently falls through its platform selection and includes the Orbis 4J headers. This is not a valid iOS configuration. A compile-time guard now stops that accidental fallback until the client-side Apple adapters exist.
- The client renderer is reached through more than `glWrapper.cpp`: `Minecraft.cpp` calls `RenderManager.StartFrame()`, `Present()`, `IsWidescreen()`, `IsHiDef()`, `StateSetViewport()`, and command-buffer methods. `Tesselator.cpp` submits vertex batches through `DrawVertices()`, including compressed and textured vertex layouts. `Textures.cpp` uploads and updates texture data through `TextureData()` and `TextureDataUpdate()`.
- `Screen::render()` already iterates and renders the screen's buttons, but `TitleScreen::render()` has its background, logo, version label, and call to `Screen::render()` inside `#if 0`. Reaching the title-screen object alone therefore does not produce a usable title menu.
- The existing portable renderer code under `ios/renderer/` currently implements matrix stacks, a legacy matrix adapter, and projection conversion to Metal clip space. Those are tested components, not a complete `C4JRender` implementation, and they are not yet connected to the client runtime.

## Rendering boundary

- `Minecraft.Client/glWrapper.cpp` maps legacy OpenGL-style calls such as `glTranslatef`, `glMatrixMode`, `glClear`, and display-list calls onto the global `RenderManager`.
- The Windows implementation contract is in `Minecraft.Client/Windows64/4JLibs/inc/4J_Render.h`. Its API directly exposes Direct3D 11 types, including `ID3D11Device`, `IDXGISwapChain`, `ID3D11Buffer`, and `D3D11_RECT`.
- The source-level renderer audit found 92 declared `C4JRender` methods and no visible `C4JRender::...` method definitions in the scanned C++ source files. The repository contains prebuilt platform renderer libraries, but no source implementation that can be reused as an iOS backend. This means a Metal backend must be implemented rather than adapted from an available renderer implementation.
- As a result, `glWrapper.cpp` is not a renderer by itself. A Metal renderer must implement the operations consumed by the game and replace D3D-specific types at the platform boundary, or the renderer interface must first be made platform-neutral.
- The platform-specific renderer libraries under the Windows/console folders are not an iOS-compatible implementation simply because the legacy wrapper resembles OpenGL.

## Input boundary

- `Minecraft.Client/Input.cpp` reads movement axes through `InputManager.GetJoypadStick_LX/LY`, queries game-action permissions, and reads controller-button state from the local player.
- A touch layer should feed the same gameplay action/input state through a dedicated iOS input adapter. It should not make the core `Input::tick` depend directly on UIKit.
- The input adapter still depends on app/game-mode/player state, so selecting `Input.cpp` alone is not enough to create a useful first build target.

## Platform header problem

- `Minecraft.Client/stdafx.h` includes `Common/Consoles_App.h` and selects one of the platform-specific `4JLibs/inc/4J_*.h` headers. Its fallback branch includes Orbis-specific headers when none of the earlier platform macros match.
- `Minecraft.Client/Common/Consoles_App.h` includes `<xuiapp.h>` and console UI/audio headers. It is not an Apple-safe common application header in its current form.
- `Minecraft.World/stdafx.h` includes platform SDK headers conditionally and falls back to a generic path that includes `<sal.h>`; that annotation header is not an iOS SDK header.
- Defining a new `IOS` macro alone would not solve this. The common headers need a deliberate Apple branch and a review of types, filesystem, threading, timing, audio, and platform services.

## Blockers before an honest Xcode target

1. Define an Apple platform abstraction for types, synchronization, filesystem/save access, timing, input, audio, and application lifecycle.
2. Identify the renderer implementation source and all functions called through `RenderManager`; design a Metal-backed implementation that satisfies the required contract.
3. Trace a supported local-world creation path that does not require console profiles, console storage, or a fake network join.
4. Build a dependency list for that path, separating portable world logic from client/UI/platform-specific translation units.
5. Add the Xcode app target only when the selected real sources and platform adapters are known. The first target should fail loudly if required engine sources are omitted; it must not present a blank shell as a successful game port.

## Evidence links

- [Minecraft runtime](../Minecraft.Client/Minecraft.cpp)
- [Desktop startup reference](../Minecraft.Client/Windows64/Windows64_App.cpp)
- [Legacy graphics wrapper](../Minecraft.Client/glWrapper.cpp)
- [Windows renderer interface](../Minecraft.Client/Windows64/4JLibs/inc/4J_Render.h)
- [Gameplay input](../Minecraft.Client/Input.cpp)
- [Client platform precompiled header](../Minecraft.Client/stdafx.h)
- [World platform precompiled header](../Minecraft.World/stdafx.h)

## Legacy vertex data preparation

- `Minecraft.Client/Tesselator.cpp` initializes `useCompactFormat360` to `false` and writes the standard vertex record as eight 32-bit words (32 bytes): position XYZ, UV, packed RGBA, packed signed-byte normal, and a final texture-metadata/padding word.
- `ios/renderer/LegacyVertexDecoder.cpp` now decodes that standard record into portable position, UV, normalized color, and normal fields. Signed normal bytes are decoded arithmetically so the `0x80` value is handled portably without relying on implementation-defined unsigned-to-signed narrowing.
- The decoder has standalone C++ tests in `ios/renderer/tests/LegacyVertexDecoderTests.cpp`, included in the mobile-input/renderer CI job. `LegacyVertex` now has compile-time layout checks for a 48-byte tightly packed record (position offset 0, UV 12, color 20, normal 36), suitable for a Metal shader using packed vector fields. The decoder source is now compiled into the iOS app target, but it is not connected to `Tesselator`, `RenderManager`, or the Metal view yet. Compact 360, PS3, and Vita layouts remain unsupported by this decoder.

## Metal primitive preparation

- The legacy renderer contract exposes `PRIMITIVE_TYPE_QUAD_LIST`, but Metal's primitive types do not include quads. `ios/renderer/QuadTriangulation.cpp` now expands each four-vertex quad into two triangles in the order `(0, 1, 2)` and `(0, 2, 3)`.
- The conversion rejects incomplete groups instead of silently dropping or guessing vertices, and it has standalone C++ tests in `ios/renderer/tests/QuadTriangulationTests.cpp`.
- This is a tested geometry-preparation utility only. `Tesselator::end()` still submits to the unavailable legacy `RenderManager`; no Metal draw call or engine integration has been added yet.
- `LegacyEngineBridge` now exposes an Objective-C++ method that accepts a standard 32-byte-per-vertex `NSData` batch, decodes it, optionally expands quads, and returns tightly packed 48-byte `LegacyVertex` records. The app's C++ core smoke test exercises a four-vertex quad through this bridge and checks that six prepared vertices are returned. This verifies the C++/Objective-C++ data boundary, not a live `Tesselator` callback or a Metal draw call. A new `LegacyVertexBatch` layer now combines decoding with primitive-aware validation: triangle lists, strips, fans, quad lists, line lists, and line strips are distinguished; quad lists are expanded to triangle lists, and invalid vertex counts are rejected. Standalone CI tests cover these cases. The bridge now uses this batch layer. The Objective-C++ bridge now accepts an explicit primitive type and reports the normalized output type, so a quad list is identified as a triangle list after expansion instead of losing that information.


## Metal batch submission path

- LegacyRenderSubmission now maps the six C4JRender::ePrimitiveType values by their verified declaration order in 4J_Render.h and accepts only VERTEX_TYPE_PF3_TF2_CB4_NB4_XW1 (the standard 32-byte record). Compressed, lit, and texgen formats are rejected rather than decoded incorrectly.
- Metal does not support triangle fans or quad lists as native primitive types. The batch preparation layer now expands both to triangle lists; triangle strips, line lists, and line strips retain their native topology. The tests verify fan winding/order and normalized primitive output.
- MetalRenderer.submitLegacyVertices(_:primitive:) now calls the Objective-C++ bridge, creates a Metal buffer from the prepared 48-byte records, and draw(in:) can submit that buffer using the normalized Metal primitive type. The Metal shader now reads the packed legacy vertex layout (position, UV, color, normal). The old cube remains only as a bootstrap fallback when no batch has been submitted.
- This is a callable data-to-Metal submission path, not yet an engine callback: Tesselator::end() still calls the unavailable RenderManager.DrawVertices() implementation and does not invoke submitLegacyVertices. The current shader also has no legacy texture sampling, lighting, depth/state integration, or camera/model-view projection hookup, so this is not yet a playable renderer.


## Tesselator-to-Metal submission hook

- Added the C-compatible LegacyMobileSubmitRenderBatch boundary in ios/renderer/IOSRenderSubmission.h. Its Objective-C++ implementation validates the standard vertex type, copies the legacy 32-byte vertex batch into NSData, and forwards it to a registered render handler.
- MetalRenderer.configure(_:) registers a handler that calls submitLegacyVertices(_:primitive:), so a batch delivered through the C boundary is decoded, normalized, uploaded to a Metal buffer, and queued for the MTKView draw loop.
- The Objective-C++ core smoke test now invokes the C boundary with a four-vertex quad batch and verifies that the registered handler receives the expected primitive and byte count.
- Minecraft.Client/Tesselator.cpp now has an IOS_PORT-conditional submission path for standard, non-compact, non-projected batches. It forwards the vertex pointer, vertex count, primitive, and standard vertex type through the C boundary. The triangle-mode special case is normalized to triangle-list before forwarding.
- This is source-level wiring, not yet a compiled engine integration: Minecraft.Client/stdafx.h still deliberately rejects IOS_PORT until client platform headers and adapters exist, and Tesselator.cpp is not part of ios/project.yml. The existing iOS archive therefore does not compile or execute this Tesselator path yet. Compact and projected vertex formats are intentionally not submitted.


## OpenGL primitive mapping correction

- Tesselator::begin/end receives legacy OpenGL primitive constants, not the renderer's compact 0..5 primitive enum. Directly casting the GL value would misclassify triangles and reject quads.
- Added LegacyGLPrimitive to map the standard GL_LINES, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN, and GL_QUADS numeric constants to the internal LegacyPrimitive enum. Unsupported modes are rejected.
- Tesselator's IOS_PORT path now uses this mapping before calling LegacyMobileSubmitRenderBatch. This corrects the earlier direct-cast assumption.
- CI compiles and runs focused tests for every supported mapping and unsupported values.


## Main-loop trace correction (verified in Minecraft.cpp)

- `Minecraft::run()` is not the active frame loop in this source revision. Its active body sets `running = true`, calls `init()`, and then returns. The former self-contained loop is inside a disabled `#if 0` block.
- The active console-oriented frame/tick work is in `Minecraft::run_middle()`. It resets the world math pools, performs tick/update work, updates sound and lighting, selects local-player viewports, calls `gameRenderer->render(...)`, and flushes graphics. This function also directly depends on console globals and services such as `ProfileManager`, `StorageManager`, `g_NetworkManager`, `InputManager`, `ui`, and the global `app`.
- `Minecraft::run_end()` only calls `destroy()`. Therefore, a new iOS host cannot simply call `Minecraft::run()` and expect a running game loop. It needs an explicit lifecycle owner that initializes the runtime, schedules the active frame/tick work, and safely shuts it down.
- `Minecraft::init()` has a concrete dependency chain: working-directory and save storage (`getWorkingDirectory`, `McRegionLevelStorageSource`), options, texture-pack repository, texture loading/stitching, fonts, `GameRenderer`, mouse/input setup, `LevelRenderer`, `ParticleEngine`, background downloader, GUI, title screen, and progress renderer. Several of these paths depend on filesystem, threading, input, and renderer services that do not yet have iOS implementations.
- Initialization also issues legacy graphics-state calls (texture/depth/alpha/cull state, projection/model-view matrices, viewport) and locks static renderer command-buffer creation. These calls must be backed by a real iOS renderer before the client initialization path can be considered integrated.
- The active `run_middle()` frame code calls `RenderManager.StateSetViewport`, `gameRenderer->render`, and `glFlush`; its game-render path depends on the renderer's viewport, texture, state, vertex, and frame lifecycle operations. A matrix submission bridge alone is not enough.
- The existing Windows64 `TemporaryCreateGameStart()` remains unsuitable as the iOS world-creation path: it configures console settings and storage, fakes a local player join, and starts the network-game thread. A separate local-world startup route must be traced and adapted without importing those console services.

**Implementation consequence:** the next safe engine milestone is not to add `Minecraft.cpp` to Xcode yet. First isolate an iOS-owned lifecycle and local-world bootstrap contract, then provide the filesystem/thread/input/audio/render services required by the exact dependency chain. Only after those boundaries exist should the real client translation units be added to the app target.


## Dedicated-server and local-world bootstrap trace (verified)

- The client runtime does not own the complete single-player simulation. The repository has a separate `MinecraftServer` implementation in `Minecraft.Client/MinecraftServer.cpp`; its `main(seed, params)` constructs the server and calls `run(seed, params)`.
- `MinecraftServer::run()` calls `initServer()`, then enters its own time-accumulated tick loop. The loop advances server ticks at `MS_PER_TICK`, and `tick()` updates the server levels, lighting, and entity state. This is a second lifecycle/thread that must be coordinated with the client frame loop.
- The current server startup is not platform-neutral. `run()` reads game-host options from global `app`; `initServer()` reads console game settings, configures console-specific network/session state, and depends on console storage/profile services. `loadLevel()` constructs `ConsoleSaveFileOriginal` (or `ConsoleSaveFileSplit`) and `McRegionLevelStorage`, then creates three `ServerLevel` dimensions.
- `loadLevel()` also depends on `g_NetworkManager.IsInSession()`, console game-host options, texture-pack state, and console save-platform metadata. A direct call to `MinecraftServer::main()` from iOS would therefore not be a valid local-world startup route.
- The client-side `Minecraft::init()` currently chooses `McRegionLevelStorageSource` for saves. Although `MemoryLevelStorageSource` exists in `Minecraft.World`, its implementation is a minimal stub (empty level list, no metadata, no-op delete/rename/conversion). It is not a ready-made persistent iOS save backend.
- The existing `MinecraftServer` creates a `ServerLevel` for the overworld and derived server levels for Nether and End. Its tick loop depends on the global server services and server-side network/player management. Reusing the server requires a real platform adapter or a carefully isolated local-host mode, not merely replacing the save path.
- The current client source also expects `MultiPlayerLevel` and `MultiplayerLocalPlayer`, with local players attached through the console networking flow. Thus, even a local world requires a compatible local client/server connection or a deliberate in-process adapter.

**Bootstrap decision:** do not wire the existing server entry point into the iOS app yet. First define the minimum iOS host services for app options, storage, timing, threads/synchronization, network-session semantics, and local-player connection. Then adapt server startup to use an iOS save implementation and an in-process local connection, while keeping the legacy world-generation and simulation code intact wherever possible.
