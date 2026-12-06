# Vulkan Renderer

A real-time renderer in C++ and Vulkan 1.3, built step by step towards physically based rendering, multithreaded command recording, and screen-space global illumination.

> Work in progress.

## Roadmap

- [x] Window, Vulkan context, swapchain
- [x] Shader hot reload (GLSL → SPIR-V at runtime)
- [x] Validation layers, frames in flight, swapchain recreation
- [ ] Dynamic rendering + synchronization2
- [ ] VMA, depth buffer, camera, glTF loading
- [ ] PBR materials + image-based lighting
- [ ] HDR + tonemapping, Dear ImGui controls
- [ ] Job system + multithreaded command recording (with profiler numbers)
- [ ] Bindless textures, GPU-driven rendering
- [ ] SSGI (port from my [OpenGL SSGI demo](https://github.com/Saurav280191/OpenGL-SSGI))

## Build

Windows, Visual Studio 2022, Vulkan SDK 1.3+.