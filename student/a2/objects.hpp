#pragma once

#include "mesh.hpp"

// CPU scene data. Mesh is shared; each Object owns only its transform state.
struct Object
{
    const Mesh* mesh = nullptr;
    Vec2 position{};
    float angle = 0; // radians
    Vec2 size{1, 1};
};

inline Mat3 translation(float x, float y)
{
    // TODO A2.1a: homogeneous 2D translation matrix.
    // Hint: Initialize Mat3 with nine entries in braces, written row by row as on paper.
    return {
        1, 0, x,
        0, 1, y,
        0, 0, 1
    };
}

inline Mat3 rotation(float radians)
{
    // TODO A2.1b: counterclockwise 2D rotation matrix.
    // Hint: Use std::cos(radians), std::sin(radians), and a Mat3 initializer. Write entries row by row.
    return {
        std::cos(radians),  -std::sin(radians), 0,
        std::sin(radians),  std::cos(radians),  0,
        0,                  0,                  1
    };
}

inline Mat3 scaling(float x, float y)
{
    // TODO A2.1c: independent x/y scaling matrix.
    // Hint: Initialize Mat3 with x/y scale factors and the homogeneous coordinate entry. No OpenGL calls are needed here.
    return {
        x, 0, 0,
        0, y, 0,
        0, 0, 1
    };
}

inline Mat3 modelMatrix(const Object& o, bool useSRT = false)
{
    // TODO A2.2: TRS normally, SRT when useSRT is true.
    // Hint: Reuse translation, rotation, scaling, and Mat3::operator*. A * B applies B first.

    if (useSRT)
    {
        Mat3 SRT;
        SRT = scaling(o.size.x, o.size.y) * rotation(o.angle);
        SRT = SRT * translation(o.position.x, o.position.y);

        return SRT;
    }

    Mat3 TRS;
    TRS = translation(o.position.x, o.position.y) * rotation(o.angle);
    TRS = TRS * scaling(o.size.x, o.size.y);

    return TRS;
}

inline std::vector<Object> makeObjects(const Mesh& mesh)
{
    // TODO A2.3: create three objects sharing mesh, with distinct position/angle/size.
    // Hint: Add Object{mesh pointer, position, angle, size} entries to std::vector<Object>. A2 positions are not measured in pixels.
    return {
        {&mesh, {0, 0}, 0, {.5f, .5f}},
        {&mesh, {-.5f, -.1f}, 0.2f, {0.3f, 0.3f}},
        {&mesh, {.5f, -.1f}, -0.2f, {0.3f, 0.3f}},
    }; // Prior assignment's single house.
}

inline void updateObject(Object& o, const App& app)
{
    // TODO A2.4: WASD translation, Q/E rotation, Z/X scale, R resets position/angle/size to (0,0)/0/(1,1); use app.dt.
    // Hint: Use app.down(GLFW_KEY_...) for held keys, app.pressed(...) for a new key press, and app.dt for frame time in seconds.
    // Only modify o; do not recreate the VBO or modify shared mesh vertices.

    if (app.down(GLFW_KEY_W))
        o.position = Vec2{ o.position.x, o.position.y + 0.5f * app.dt };
    
    if(app.down(GLFW_KEY_A))
        o.position = Vec2{ o.position.x - 0.5f * app.dt, o.position.y };

    if (app.down(GLFW_KEY_S))
        o.position = Vec2{ o.position.x , o.position.y - 0.5f * app.dt };

    if (app.down(GLFW_KEY_D))
        o.position = Vec2{ o.position.x + 0.5f * app.dt, o.position.y };

    if (app.down(GLFW_KEY_Q))
        o.angle = o.angle + 0.5f * app.dt;

    if (app.down(GLFW_KEY_E))
        o.angle = o.angle - 0.5f * app.dt;

    constexpr float maxSize = 50.f;
    if (app.down(GLFW_KEY_Z))
    {
        float nextSize = o.size.x + 0.5f * app.dt;
        nextSize = std::min(maxSize, nextSize);

        o.size = Vec2{ nextSize, nextSize };
        
    }

    constexpr float minSize = 0.1f;
    if (app.down(GLFW_KEY_X))
    {
        float nextSize = o.size.x - 0.5f * app.dt;
        nextSize = std::max(minSize, nextSize);

        o.size = Vec2{ nextSize, nextSize };
    }

    if (app.pressed(GLFW_KEY_R))
    {
        o.position = { 0, 0 };
        o.angle = 0;
        o.size = { 1, 1 };
    }
}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // TODO A2.5: compute model matrix and upload uModel
    // Hint: Use the GLint returned by glGetUniformLocation(program, "uModel") with glProgramUniformMatrix3fv(program, location, count, transpose, data). Access matrix data with m.data().
    // (column-major, transpose GL_FALSE).
    // glProgramUniformMatrix3fv uploads to the named program.

    Mat3 mat = modelMatrix(o, useSRT);

    GLint uModelLoc = glGetUniformLocation(program, "uModel");
    glProgramUniformMatrix3fv(program, uModelLoc, 1, GL_FALSE, mat.m.data());

    drawMesh(*o.mesh);
}
