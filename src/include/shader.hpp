#pragma once
#include <glad/glad.h>

class Shader {
public:
    Shader(const char* vertSrc, const char* fragSrc);
    ~Shader();
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const { glUseProgram(id_); }
    GLuint id() const { return id_; }

private:
    GLuint id_ = 0;
};
