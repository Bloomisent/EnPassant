#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

#include <glad/glad.h>

#include "include/handler.hpp"
#include "include/mesh.hpp"
#include "include/primitives.hpp"
#include "include/shader.hpp"
#include "include/shaders.hpp"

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

static void Run(HandlerTupleOne* app) {
    Shader shader(shaders::kBasicVert, shaders::kBasicFrag);
    MakeTriangle(); MakeRectangle();

    while (app->running) {
        Receive_Events(app);

        glClearColor(25 / 255.f, 40 / 255.f, 65 / 255.f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        DrawObjects();

        SDL_GL_SwapWindow(app->win);
    }
    ClearObjects();
}

int main() {
    HandlerTupleOne* app = Init_Prog("Quist", window_size);
    Run(app);
    HandlerTupleOne_Destroy(app);
    Exit_Prog();
    return 0;
}
