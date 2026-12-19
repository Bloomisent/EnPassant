#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

#include <glad/glad.h>

#include "include/handler.hpp"
#include "include/shader.hpp"

const Vector2 window_size = {
    1000.0f,
    800.0f
};

const char* vertSrc = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
out vec3 vColor;
void main() {
    vColor = aColor;
    gl_Position = vec4(aPos, 1.0);
}
)";

const char* fragSrc = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;
void main() {
    FragColor = vec4(vColor, 1.0);
}
)";

int main() {
    HandlerTupleOne* init = Init_Prog("Quist", window_size);
    SDL_Window* window = init->win;
    SDL_GLContext context = init->gl;
    bool *running = &(init->running);

    GLuint vao = 0, vbo = 0;
    {   // scope so Shader is destroyed BEFORE the GL context is
        Shader shader(vertSrc, fragSrc);

        float verts[] = {
            -0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
                0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,
                0.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,
        }; // vertices for a triangle, x, y, z, | r, g, b

        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);

        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof verts, verts, GL_STATIC_DRAW);

        // position (3 floats, starts at byte 0)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // colour (3 floats, starts after the first 3)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        while (*running) {
            Receive_Events(init);

            glClearColor(25/255.f, 40/255.f, 65/255.f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.use();
            glBindVertexArray(vao);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            SDL_GL_SwapWindow(window);
        }

        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
    }

    HandlerTupleOne_Destroy(init);
    Exit_Prog();
    return 0;
}
