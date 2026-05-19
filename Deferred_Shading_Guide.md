# Implementing Deferred Shading in Qt OpenGL

This document details the architectural changes, debugging tools, and critical OpenGL nuances encountered while migrating the `ShadersViewer` project from a standard Forward Rendering pipeline to a **Deferred Shading** pipeline.

---

## 1. Architectural Changes: The Two-Pass Pipeline

In traditional Forward Rendering, every object calculates its own lighting as it is drawn. This becomes incredibly slow if you have many lights, as the complex lighting math is calculated for geometry that might end up hidden behind other objects.

Deferred Shading solves this by splitting the rendering into two distinct passes:

### Pass 1: The Geometry Pass (The G-Buffer)
Instead of calculating lighting, the first pass simply extracts all the raw geometric and material data of the scene and saves it into textures. 

*   **FBO Setup:** We created a new Framebuffer Object (`gBuffer`) in `MyGLWidgetScene::initGBuffer()`.
*   **Multiple Render Targets (MRTs):** We attached three separate textures to this FBO to store our data simultaneously:
    1.  `gPosition` (`GL_RGB16F`): Stores the precise 3D View Space coordinates (X, Y, Z) of every pixel. High precision (16-bit float) is required so lighting math doesn't look banded.
    2.  `gNormal` (`GL_RGB16F`): Stores the interpolated View Space normals.
    3.  `gAlbedoSpec` (`GL_RGBA`): Stores the raw diffuse color/texture (RGB) and the specular power (A).
*   **Shaders:** We created `gbuffer.vert` and `gbuffer.frag`. These shaders completely ignore lighting. They simply take the vertex data, transform it into View Space, and output the data directly to `location = 0, 1, 2` for the FBO to catch.

### Pass 2: The Lighting Pass
Once the G-Buffer is populated, the complex 3D geometry is no longer needed. 

*   **The Full-Screen Quad:** We bind the default screen framebuffer. We then draw a simple 2D rectangle (a "Quad") composed of just two triangles that perfectly covers the entire screen.
*   **Texture Binding:** We bind `gPosition`, `gNormal`, and `gAlbedoSpec` to texture units `GL_TEXTURE0`, `GL_TEXTURE1`, and `GL_TEXTURE2`.
*   **Shaders:** We created `deferred_light.vert` (which just positions the 2D quad) and `deferred_light.frag`. This fragment shader executes exactly once for every pixel on the screen. It samples the three textures to reconstruct the 3D position and normal of that pixel, and then executes the Phong lighting math (Ambient + Diffuse + Specular).

---

## 2. Debugging Features & Modes

Because Deferred Shading relies entirely on the intermediate textures created in Pass 1, any mistake in the G-Buffer will silently destroy the Lighting Pass. To combat this, we implemented a `mode` uniform that allows us to visualize the raw data.

1.  **Mode 1 (Normals) - `vec4(abs(Normal), 1.0)`**:
    *   Visualizes the surface direction. X, Y, and Z map to Red, Green, and Blue. We use `abs()` because normals facing away (e.g., negative X) would otherwise clamp to black.
2.  **Mode 2 (Position/Depth) - `vec4(abs(FragPos) / 5.0, 1.0)`**:
    *   Visualizes the spatial layout in View Space. 
    *   *Depth (Z-axis)*: Maps to Blue. Because the camera looks down the negative Z-axis, all objects have negative Z values. Using `abs()` allows the negative depths to render as positive Blue.
    *   *Horizontal (X-axis)*: Maps to Red.
    *   *Vertical (Y-axis)*: Maps to Green.
3.  **Mode 3 (Albedo) - `vec4(Diffuse, 1.0)`**:
    *   Shows the raw diffuse color without any shadows, highlights, or 3D shading.
4.  **Mode 4 (Full)**:
    *   Executes the standard lighting model using the G-Buffer data.

---

## 3. The Critical Qt Framebuffer Error (The "Blue Screen" Bug)

The most difficult bug encountered during implementation was the "Blue Screen" issue, where the geometry pass succeeded, but the lighting pass failed to appear on screen.

### The Standard OpenGL Way
In standard C++ OpenGL (e.g., using GLFW or SDL), when you are finished drawing to a custom Framebuffer Object (like our G-Buffer), you return to drawing to the actual computer screen by binding Framebuffer `0`:
```cpp
// Works in standard OpenGL
glBindFramebuffer(GL_FRAMEBUFFER, 0); 
```
Framebuffer `0` represents the raw Window Manager surface provided by the operating system.

### The Qt `QOpenGLWidget` Quirk
Qt does not allow your OpenGL code to draw directly to the OS window surface. Because Qt needs to composite your 3D scene alongside other 2D UI elements (like buttons, menus, and layouts), `QOpenGLWidget` forces all OpenGL rendering into a hidden, Qt-managed intermediate Framebuffer. 

### What Went Wrong
By calling `glBindFramebuffer(GL_FRAMEBUFFER, 0)`, the rendering pipeline completely bypassed Qt. The lighting shader dutifully drew the full-screen quad to the raw, invisible OS surface. 

Meanwhile, Qt grabbed its own intermediate Framebuffer to display on the screen. Because we had only cleared Qt's Framebuffer (using `glClearColor`), Qt proudly presented a completely empty, solid blue rectangle to the user.

### The Solution
When using `QOpenGLWidget`, you must never bind `0` to return to the screen. Instead, you must ask Qt for the ID of its managed Framebuffer:
```cpp
// The correct way in Qt
glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
```
This ensures the full-screen quad is drawn onto the specific canvas that Qt intends to composite and display to the user.

---

## 4. Other Notable Fixes
*   **Depth Testing:** When drawing the full-screen quad in Pass 2, `glDisable(GL_DEPTH_TEST)` must be called. If left enabled, the quad might fail the depth test against whatever depth values were left over from previous clears, resulting in the quad not drawing.
*   **Perspective Distortion:** A very wide Field of View (e.g., 90 degrees) causes radial stretching for objects on the edges of the screen. Reducing the FOV to a natural 45–60 degrees eliminates this "fisheye" distortion.
