#pragma once
#include "course.hpp"
using namespace course;

struct Mesh 
{
    GLuint vao=0,vbo=0,ebo=0;
    GLsizei indexCount=0;
    Mesh()=default;
    Mesh(const Mesh&)=delete; 
    Mesh& operator=(const Mesh&)=delete;
    ~Mesh()
    {
        glDeleteVertexArrays(1,&vao);
        glDeleteBuffers(1,&vbo);
        glDeleteBuffers(1,&ebo);
    }
};

inline std::vector<Vertex> houseVertices()
{
    // TODO A1.1: build wall, roof, door, and window vertices (x,y,r,g,b).
    // Hint: Build CPU positions and colors in std::vector<Vertex>; no OpenGL calls are needed here.
    // In A1, (0, 0) maps to the screen center; x/y are normalized coordinates, not pixels.
    // Build the whole house around local (0, 0), using the center of its outer bounds
    // as the origin: (minX + maxX) / 2 = (minY + maxY) / 2 = 0.
    // A2 rotates/scales about this local origin, then places it at Object::position in TRS mode.
    // Center the whole house, not each roof/wall/door/window separately.
    // The starter roof below is only a drawing check; it is not a centered complete house.

    std::vector<Vertex> houseVertices = {
        // 벽 (베이지) 0~3
        { -0.50f, -0.60f,  0.93f, 0.85f, 0.70f },
        {  0.50f, -0.60f,  0.93f, 0.85f, 0.70f },
        {  0.50f,  0.10f,  0.93f, 0.85f, 0.70f },
        { -0.50f,  0.10f,  0.93f, 0.85f, 0.70f },

        // 지붕 (빨강) 4~6
        { -0.60f,  0.10f,  0.70f, 0.20f, 0.15f },
        {  0.60f,  0.10f,  0.70f, 0.20f, 0.15f },
        {  0.00f,  0.60f,  0.70f, 0.20f, 0.15f },

        // 문 (갈색) 7~10
        { -0.12f, -0.60f,  0.45f, 0.28f, 0.15f },
        {  0.12f, -0.60f,  0.45f, 0.28f, 0.15f },
        {  0.12f, -0.20f,  0.45f, 0.28f, 0.15f },
        { -0.12f, -0.20f,  0.45f, 0.28f, 0.15f },

        // 오른쪽 창문 (하늘색) 11~14
        {  0.20f, -0.25f,  0.60f, 0.80f, 0.95f },
        {  0.40f, -0.25f,  0.60f, 0.80f, 0.95f },
        {  0.40f, -0.05f,  0.60f, 0.80f, 0.95f },
        {  0.20f, -0.05f,  0.60f, 0.80f, 0.95f },

        // 왼쪽 창문 (하늘색) 15~18
        { -0.40f, -0.25f,  0.60f, 0.80f, 0.95f },
        { -0.20f, -0.25f,  0.60f, 0.80f, 0.95f },
        { -0.20f, -0.05f,  0.60f, 0.80f, 0.95f },
        { -0.40f, -0.05f,  0.60f, 0.80f, 0.95f },
    };

    return houseVertices;
}
inline std::vector<unsigned> houseIndices()
{
    // TODO A1.2: add triangle indices for all four house parts.
    // Hint: Add vertex indices to std::vector<unsigned>, with three indices per triangle.
    std::vector<GLuint> houseIndices = {
     0,  1,  2,   2,  3,  0,   // 벽
     4,  5,  6,                // 지붕
     7,  8,  9,   9, 10,  7,   // 문
    11, 12, 13,  13, 14, 11,   // 오른쪽 창문
    15, 16, 17,  17, 18, 15,   // 왼쪽 창문
    };
    return houseIndices;
}
inline void createMesh(Mesh& mesh,const std::vector<Vertex>& vertices,const std::vector<unsigned>& indices)
{
    require(mesh.vao==0,"Create each immutable mesh only once");
    if(vertices.empty()||indices.empty())
        return;
    // TODO A1.3: glCreateBuffers + glNamedBufferStorage for VBO/EBO; byte sizes, flags=0.
    // Hint: Use glCreateBuffers(count, names) and glNamedBufferStorage(buffer, byteSize, data, flags).
    // Use size() * sizeof(element type) and data().
    // Create names in mesh.vbo / mesh.ebo and upload the supplied arrays.
    glCreateBuffers(1, &mesh.vbo);
    glCreateBuffers(1, &mesh.ebo);
    glNamedBufferStorage(mesh.vbo, vertices.size() * sizeof(Vertex), vertices.data(), 0);
    glNamedBufferStorage(mesh.ebo, indices.size() * sizeof(unsigned), indices.data(), 0);

    // TODO A1.4: create VAO, attach VBO to binding 0, attach EBO.
    // Hint: Use glCreateVertexArrays, glVertexArrayVertexBuffer(vao, binding, buffer, offset, stride), and glVertexArrayElementBuffer.
    // Binding index 0; offset 0; stride sizeof(Vertex).
    glCreateVertexArrays(1, &mesh.vao);
    glVertexArrayVertexBuffer(mesh.vao, 0, mesh.vbo, 0, sizeof(Vertex));
    glVertexArrayElementBuffer(mesh.vao, mesh.ebo);

    // TODO A1.5: configure position (location 0, 2 floats) and color (location 1, 3 floats).
    // Hint: Use glVertexArrayAttribFormat, glVertexArrayAttribBinding, and glEnableVertexArrayAttrib.
    // Use offsetof(Vertex, x) / offsetof(Vertex, r) for byte offsets.
    // Both attributes use VBO binding index 0. u/v are not enabled yet.
    glEnableVertexArrayAttrib(mesh.vao, 0);
    glVertexArrayAttribBinding(mesh.vao, 0, 0);
    glVertexArrayAttribFormat(mesh.vao, 0, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, x));

    glEnableVertexArrayAttrib(mesh.vao, 1);
    glVertexArrayAttribBinding(mesh.vao, 1, 0);
    glVertexArrayAttribFormat(mesh.vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, r));

    mesh.indexCount=GLsizei(indices.size());
}
inline void drawMesh(const Mesh& mesh)
{
    if(!mesh.vao)
        return; // Keeps an unfinished starter runnable.
    // TODO A1.6: bind VAO and issue the indexed draw call.
    // Hint: Use glBindVertexArray followed by glDrawElements(mode, count, type, indices), with GL_TRIANGLES, GL_UNSIGNED_INT, and nullptr for the EBO start offset.
    // Count means number of indices, not number of triangles.
    glBindVertexArray(mesh.vao);
    glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
}
