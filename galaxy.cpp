#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

const int W = 780, H = 480;
const float TILT = 0.45f;

struct Dot { float x, y, size; Color color; };

std::mt19937 rng(7);
std::vector<Dot> dots;

float uniform(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); }
int randint(int a, int b)       { return std::uniform_int_distribution<int>(a, b)(rng); }
float gauss(float m, float s)   { return std::normal_distribution<float>(m, s)(rng); }

Color glow(float h, float v = 1.0f) {
    h -= std::floor(h);
    return ColorFromHSV(h * 360.0f, 0.7f, v);
}

void dot(float x, float y, float size, Color c) {
    dots.push_back({W / 2.0f + x, H / 2.0f - y, size, c});
}

void place(float x, float y, float size, Color color) {
    y *= 0.55f;
    float c = std::cos(TILT), s = std::sin(TILT);
    dot(x * c - y * s, x * s + y * c, size, color);
}

void cloud(float spread, float size, Color color) {
    float r = gauss(0, spread);
    float a = uniform(0, 6.283f);
    place(r * std::cos(a), r * std::sin(a), size, color);
}

void stars() {
    for (int i = 0; i < 140; i++) {
        float x = randint(-385, 385);
        float y = randint(-235, 235);
        dot(x, y, randint(1, 3), WHITE);
    }
}

void dust() {
    for (int i = 0; i < 700; i++)
        cloud(120, randint(2, 4), glow(0.7f, 0.3f));
}

void arms(int count) {
    for (int i = 0; i < count; i++) {
        for (int k = 0; k < 4; k++) {
            float d = (float)i / count;
            float a = k * PI / 2 + d * 5.5f;
            float r = 10 + d * 290;
            float s = 4 + d * 26;
            float x = r * std::cos(a) + gauss(0, s);
            float y = r * std::sin(a) + gauss(0, s);
            float hue = 0.13f - d * 0.55f;
            float v = uniform(0.6f, 1.0f);
            int size = randint(2, 4);
            place(x, y, size, glow(hue, v));
        }
    }
}

void core() {
    for (int i = 0; i < 260; i++)
        cloud(26, randint(2, 5), glow(0.12f));
}

void sparkle() {
    for (int i = 0; i < 40; i++)
        cloud(150, randint(5, 8), WHITE);
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(W, H, "Neon Galaxy - C++");
    SetTargetFPS(60);

    stars(); dust(); arms(900); core(); sparkle();
    dot(0, 0, 26, Color{255, 243, 196, 255});

    size_t shown = 0;
    while (!WindowShouldClose()) {
        shown = std::min(shown + 12, dots.size());

        BeginDrawing();
        ClearBackground(Color{3, 3, 11, 255});
        for (size_t i = 0; i < shown; i++)
            DrawCircleV({dots[i].x, dots[i].y}, dots[i].size / 2.0f, dots[i].color);
        EndDrawing();
    }
    CloseWindow();
}
