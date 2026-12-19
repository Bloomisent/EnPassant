#include <glad/glad.h>
#include <cstddef>   // offsetof
#include "../include/mesh.hpp"

Mesh::Mesh(const std::vector<Vertex>& v) : count_(static_cast<GLsizei>(v.size())) {
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vertex), v.data(), GL_STATIC_DRAW);

    // The Vertex struct now describes the layout, so no hand-counted byte offsets
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

Mesh::~Mesh() { release(); }

void Mesh::release() {
    glDeleteVertexArrays(1, &vao_);   // deleting 0 is silently ignored by GL
    glDeleteBuffers(1, &vbo_);
    vao_ = vbo_ = 0;
    count_ = 0;
}

Mesh::Mesh(Mesh&& o) noexcept : vao_(o.vao_), vbo_(o.vbo_), count_(o.count_) {
    o.vao_ = o.vbo_ = 0;
    o.count_ = 0;
}

Mesh& Mesh::operator=(Mesh&& o) noexcept {
    if (this != &o) {
        release();
        vao_ = o.vao_;  vbo_ = o.vbo_;  count_ = o.count_;
        o.vao_ = o.vbo_ = 0;  o.count_ = 0;
    }
    return *this;
}

void Mesh::draw() const {
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, count_);
}
