#pragma once

struct Vector2 {
    double x;
    double y;
};

struct Vector3 {
    double x;
    double y;
    double z;
};

struct Color {
    int r;
    int g;
    int b;
    float a;
};

struct Camera {
    Vector3 position;
    Vector3 rotation;
    Vector3 origin;
};
