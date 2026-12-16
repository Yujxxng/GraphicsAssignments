#pragma once

#include "objects.hpp"

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // TODO A3.1: inverse camera pose; inverse rotation after inverse translation.
    // Hint: Reuse A2 rotation, translation, and Mat3 multiplication to construct the inverse camera transform.

    return rotation(-c.angle) * translation(-c.position.x, -c.position.y);
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // TODO A3.2: map the visible camera rectangle to clip-space xy in [-1, 1] with w = 1.
    // Hint: Reuse A2 scaling. Map each camera half-extent to 1 in NDC.
    float w = 2.0f / (c.height * aspect);
    float h = 2.0f / c.height;
    return scaling(w, h);
}

inline void updateCamera(Camera& c, const App& app)
{
    // TODO A3.3: arrows pan, U/J rotate, =/- zoom, C resets; clamp height to [2, 20].
    // Hint: Use app.down, app.pressed, and app.dt. Limit height with std::clamp or std::min/std::max.
    // Pan in world axes. Camera motion does not edit Object positions.
    if (app.down(GLFW_KEY_LEFT))
        c.position.x -= 0.5f * app.dt;

    if (app.down(GLFW_KEY_RIGHT))
        c.position.x += 0.5f * app.dt;

    if (app.down(GLFW_KEY_UP))
        c.position.y += 0.5f * app.dt;

    if (app.down(GLFW_KEY_DOWN))
        c.position.y -= 0.5f * app.dt;

    if (app.down(GLFW_KEY_U))
        c.angle -= 0.1f * app.dt;

    if (app.down(GLFW_KEY_J))
        c.angle += 0.1f * app.dt;

    if (app.down(GLFW_KEY_EQUAL))
    {
        c.height -= 0.5f * app.dt;
        c.height = std::clamp(c.height, 2.f, 20.f);
    }

    if (app.down(GLFW_KEY_MINUS))
    {
        c.height += 0.5f * app.dt;
        c.height = std::clamp(c.height, 2.f, 20.f);
    }

    if (app.pressed(GLFW_KEY_C))
    {
        c.position = {};
        c.angle = 0.f;
        c.height = 6.f;
    }
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    // TODO A3.4: place houses both inside and outside the initial camera view.
    // Hint: Use std::vector<Object> with a shared mesh pointer. Determine the visible region from the initial camera height and aspect ratio.
    std::vector<Object> objects;

    for (int y = -1; y <= 1; ++y)
    {
        for (int x = -1; x <= 1; ++x)
        {
            objects.push_back({
                &mesh,
                { x * 2.5f, y * 1.8f },
                (x + y) * 0.1f,
                { 0.5f, 0.5f }
             });
        }
    }

    for (int i = 0; i < 4; ++i)
    {
        objects.push_back({
            &mesh,
            { -7.0f, (i - 1.5f) * 1.8f },
            i * 0.15f,
            { 0.5f, 0.5f }
        });

        objects.push_back({
            &mesh,
            { 7.0f, (i - 1.5f) * 1.5f },
            -i * 0.15f,
            { 0.5f, 0.5f }
        });
    }
    
    return objects;
}

inline void uploadCamera(GLuint program, const Camera& c, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // TODO A3.5: compute aspect from framebuffer pixels;
    // Hint: Use viewMatrix, cameraToClipSpace, glGetUniformLocation, and glProgramUniformMatrix3fv. Use floating-point division for aspect and GL_FALSE for transpose.
    // upload uView and uCameraToClipSpace.
    // Matrices are column-major.

    float aspect = static_cast<float>(width) / height;

    Mat3 view = viewMatrix(c);
    Mat3 clip = cameraToClipSpace(c, aspect);

    GLint uViewLoc = glGetUniformLocation(program, "uView");
    glProgramUniformMatrix3fv(program, uViewLoc, 1, GL_FALSE, view.m.data());

    GLint uClipLoc = glGetUniformLocation(program, "uCameraToClipSpace");
    glProgramUniformMatrix3fv(program, uClipLoc, 1, GL_FALSE, clip.m.data());
}
