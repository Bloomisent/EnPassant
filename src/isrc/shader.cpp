#include <glad/glad.h>
#include <iostream>
#include "../include/shader.hpp"

static GLuint Compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);

    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, sizeof log, nullptr, log);
        std::cerr << "Shader compile error:\n" << log << '\n';
    }
    return s;
}

Shader::Shader(const char* vertSrc, const char* fragSrc) {
    GLuint v = Compile(GL_VERTEX_SHADER, vertSrc);
    GLuint f = Compile(GL_FRAGMENT_SHADER, fragSrc);

    id_ = glCreateProgram();
    glAttachShader(id_, v);
    glAttachShader(id_, f);
    glLinkProgram(id_);

    GLint ok;
    glGetProgramiv(id_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(id_, sizeof log, nullptr, log);
        std::cerr << "Shader link error:\n" << log << '\n';
    }

    glDeleteShader(v);
    glDeleteShader(f);
}

Shader::~Shader() { glDeleteProgram(id_); }
