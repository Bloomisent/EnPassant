#pragma once
#include <glad/glad.h>
#include <vector>

struct Vertex {
    float pos[3];
    float color[3];
};

class Mesh {
public:
    explicit Mesh(const std::vector<Vertex>& vertices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void draw() const;

private:
    void release();

    GLuint  vao_ = 0;
    GLuint  vbo_ = 0;
    GLsizei count_ = 0;
};
