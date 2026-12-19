#include <vector>
#include "../include/primitives.hpp"

std::vector<Mesh*> objects;

Mesh MakeTriangle(void) {
    Mesh x = Mesh({
        {{-0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.0f,  0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}},
    });
    objects.push_back(&x);
    return x;
}

Mesh MakeRectangle(void) {
    Mesh x = Mesh({
        {{-1.0f, -0.65f, 0.0f}, {1.0f, 0.0f, 0.0f}},
        {{ 1.0f,  0.65f, 0.0f}, {0.5f, 0.0f, 0.0f}},
        {{-1.0f,  0.65f, 0.0f}, {1.0f, 0.0f, 0.5f}},
        {{ 1.0f, -0.65f, 0.0f}, {0.5f, 0.5f, 0.0f}},
    });
    objects.push_back(&x);
    return x;
}

void DrawObjects(void) {
    for (auto object : objects) {
        object->draw();
    }
    return (void)0;
}

void ClearObjects(void) {
    objects.clear();
    return (void)0;
}
