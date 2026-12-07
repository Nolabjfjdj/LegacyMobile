# iOS source audit

This is a source-level inventory, not a successful build report. The repository has not yet been compiled for iOS.

## Findings from the current repository

- `Minecraft.Client/Minecraft.Client.vcxproj` lists 668 C++ translation units and 911 headers; `Minecraft.World/Minecraft.World.vcxproj` lists 715 C++ translation units and 846 headers. These counts were confirmed by the CI source-inventory run.
- Its project configurations target ARM64EC, Durango, ORBIS, PS3, PSVita, Win32, x64, and Xbox 360. There is no iOS configuration.
- The project contains console-specific save implementations such as `ConsoleSaveFileInputStream.cpp`, `ConsoleSaveFileOutputStream.cpp`, and other `ConsoleSaveFile*.cpp` files. These must not be added blindly to an iOS target.
- Platform macros in the project include `_XBOX`, `__PS3__`, `__PSVITA__`, `WIN32`, and `_DURANGO`. Source selection and platform abstractions must be reviewed before compiling on Apple platforms.
- Both `Minecraft.Client/stdafx.h` and `Minecraft.World/stdafx.h` conditionally include platform SDKs such as `windows.h`, `d3d11.h`, DirectX headers, and Sony console SDK headers. The iOS target must define a deliberate Apple platform path and must not accidentally fall through into console-only assumptions.
- `Minecraft.Client/Windows64/Windows64_App.cpp` contains a desktop/console application subclass and a test-world startup path named `TemporaryCreateGameStart()`. It depends on `CMinecraftApp`, profile/storage managers, a fake local player join, and a `C4JThread` network-game thread. It is a useful reference for startup behavior, but is not an iOS entry point that can simply be compiled as-is.
- `Minecraft.Client/Input.cpp` implements gameplay input updates using `Minecraft`, `LocalPlayer`, game mode, and world state. It may be reusable behind a new touch-input adapter, but its platform-facing callers and event source still need tracing.
- `Minecraft.Client/glWrapper.cpp` forwards legacy-style graphics calls to `RenderManager`; it is a compatibility wrapper, not a standalone renderer. Reusing it alone will not provide Metal rendering.
- An earlier GitHub file-content request returned an empty/unsupported response for `Minecraft.Client/Minecraft.Client.vcxproj`, but the CI parser successfully read it and counted 668 sources and 911 headers. The project file is not empty; its platform configurations and source list still need analysis for iOS.
- `ios/project.yml` is the committed XcodeGen specification. CI generates `ios/LegacyMobile.xcodeproj` and can archive/package the current app target. That target is still a host/demo target: it links a small subset of portable `Minecraft.World` sources and the standalone vertex decoder/quad-triangulation utilities under `ios/renderer/`, but it does not compile `Minecraft.Client/Minecraft.cpp` or the actual game runtime. The generated IPA is therefore not evidence of a playable Minecraft port.
- The world precompiled header has an explicit `IOS_PORT` branch, but the client precompiled header does not. Its platform-header selection would otherwise fall through to Orbis headers. A compile-time guard now makes that unsupported configuration fail explicitly instead of pretending it is an Apple build.
- The existing `ios/renderer/` code covers matrix operations and Metal clip-space conversion only. The client frame loop also requires frame lifecycle, vertex submission, texture management, render state, command buffers, viewport handling, and other `C4JRender` operations. The matrix adapter must not be described as a complete Metal backend.
- `Tesselator::end()` sends legacy vertex buffers to `RenderManager.DrawVertices()`; `Minecraft::run_middle()` owns frame start/present calls; and `Textures.cpp` uploads texture data. These are concrete integration points for a future renderer, but the client source set is not yet in the Xcode target.
- The renderer API audit found 92 declared `C4JRender` methods and no visible `C4JRender::...` definitions in the scanned C++ source files. The repository includes prebuilt renderer libraries for existing platforms, but no source implementation that can be reused as an iOS backend. A Metal backend must be implemented rather than linked from those platform binaries.

## Porting implications

1. Do not try to compile all 715 world translation units as one first step. Trace the app entry point and dependency chain from the desktop startup path into the game loop, world creation, and renderer.
2. Separate portable game/world logic from filesystem, threading, audio, input, and console-save code.
3. Do not assume the Windows renderer can be reused on iOS. A real iOS rendering backend and a shared boundary from game rendering calls are required.
4. The XcodeGen app target already exists as a generated host target. Do not treat it as an integrated game target. Expand it to real engine sources only after a minimal source set and its required dependencies have been identified.
5. Keep the unsigned IPA workflow, but treat its artifact as a packaging/build result, not proof that the game is playable. An unsigned IPA is not ready for ordinary installation on an iPhone without a signing/sideloading path.

## Repeatable audit

Run `python3 ios/tools/audit_sources.py` from the repository root. The script parses the two Visual Studio project files, records configured platforms and C++ source/header counts, flags platform-specific names in the project lists and platform precompiled headers, and writes `ios/source-inventory.json`. CI writes the generated inventory under `build/ios/source-inventory.json` and uploads it as the `LegacyMobile-source-inventory` artifact. This is an inventory only; it does not compile the game.

## Next source-level milestone

Trace the client startup path into the game loop, world creation, and rendering, then map every dependency reached by that path. The current CI inventory confirms 668 client sources and 715 world sources, but neither project defines an iOS target. Use that dependency map to select a small, real C++ source set for the first Xcode target. The current IPA job can package the host target, but that artifact is only a build of the demo shell. The next actual engine milestone is a platform-neutral `C4JRender` contract and a Metal implementation, followed by the client startup dependency chain.

- The standard `Tesselator` vertex record is 32 bytes when compact mode is off: XYZ floats, UV floats, packed RGBA, packed signed-byte normal, and one trailing metadata/padding word. A portable decoder and standalone tests now exist under `ios/renderer/`; the decoder and quad triangulator are now included in the iOS app target, and `LegacyVertex` has compile-time 48-byte/field-offset checks for a packed Metal buffer layout. They are not yet wired into the engine or Metal renderer, and the decoder does not decode compact 360, PS3, or Vita records. `LegacyEngineBridge` now exposes an Objective-C++ conversion method for standard vertex batches, and the app's core smoke test runs a four-vertex quad through decode plus triangulation and verifies the six-vertex output size. This validates the bridge boundary only; there is still no live `Tesselator` submission or Metal draw call. A new `LegacyVertexBatch` layer now validates primitive-specific vertex counts, preserves non-quad primitive types, and converts quad lists into triangle lists. Standalone CI tests cover triangle/line lists, quad conversion, and invalid counts; the iOS app target also compiles this layer. The Objective-C++ bridge now accepts an explicit primitive type and reports the normalized output type, so a quad list is identified as a triangle list after expansion instead of losing that information.

- Metal cannot consume the legacy `QUAD_LIST` primitive directly. A tested portable helper now converts standard decoded quad vertices to a triangle list with two triangles per quad. It rejects vertex counts not divisible by four and is not yet connected to `Tesselator` or a Metal draw pipeline.


## Metal vertex submission progress

- The renderer submission adapter maps the six legacy primitive enum values in the verified order from C4JRender::ePrimitiveType and rejects non-standard vertex formats. The standard vertex type is the 32-byte PF3_TF2_CB4_NB4_XW1 layout; compressed, lit, and texgen variants remain unsupported.
- Triangle fans are now expanded to triangle lists in addition to quad lists, because Metal has no triangle-fan primitive. Triangle strips and both line primitive types remain native. Standalone tests cover the conversion and the normalized output type.
- MetalRenderer.submitLegacyVertices(_:primitive:) calls LegacyEngineBridge, allocates a Metal buffer for the 48-byte decoded records, and the draw loop can render the submitted batch. Shaders.metal now consumes the packed legacy position/UV/color/normal layout. The cube remains a bootstrap fallback until a batch is submitted.
- This does not yet connect Tesselator::end() to Metal: RenderManager.DrawVertices() still has no iOS implementation. The current shader also lacks legacy texture sampling, lighting, depth/render-state integration, and the engine's model-view/projection matrices. The iOS app is still not a playable Minecraft build.


## Tesselator submission boundary progress

- Added ios/renderer/IOSRenderSubmission.h with a C-compatible entry point for legacy render batches. The Objective-C++ implementation validates standard vertex format and primitive range, copies the source batch, and invokes a registered handler.
- The Swift Metal renderer registers that handler during configure(_:) ; the handler routes batches into the existing decode/Metal-buffer path. The app smoke test exercises the C boundary and validates the callback arguments.
- Minecraft.Client/Tesselator.cpp now contains an IOS_PORT-conditional path that forwards standard, non-compact, non-projected batches through the boundary. Its triangle-mode special case is sent as a triangle list.
- The engine-side call is not yet compiled or run. The client precompiled header still has an intentional IOS_PORT error guard, and Tesselator.cpp is not included in the Xcode target. This does not yet mean the actual Minecraft runtime submits frames to Metal.


## OpenGL primitive mapping correction

- Tesselator::begin/end receives legacy OpenGL primitive constants, not the renderer's compact 0..5 primitive enum. Directly casting the GL value would misclassify triangles and reject quads.
- Added LegacyGLPrimitive to map the standard GL_LINES, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN, and GL_QUADS numeric constants to the internal LegacyPrimitive enum. Unsupported modes are rejected.
- Tesselator's IOS_PORT path now uses this mapping before calling LegacyMobileSubmitRenderBatch. This corrects the earlier direct-cast assumption.
- CI compiles and runs focused tests for every supported mapping and unsupported values.
