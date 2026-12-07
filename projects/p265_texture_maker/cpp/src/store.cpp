#include "app.hpp"

int mix_hash(int seed, int x, int y, int cell) {
    long long h = (1LL * seed * 131 + 1LL * x * 4099 + 1LL * y * 65537 + 1LL * cell * 7) % kHashMod;
    h = (h * 31 + 17) % kHashMod;
    h = (h * h + 13) % kHashSub;
    return static_cast<int>(h);
}

int clamp_value(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

Canvas::Canvas() {
    width = 0;
    height = 0;
}

Canvas::Canvas(int w, int h, int base) {
    width = w;
    height = h;
    int filled = clamp_value(base);
    grid.assign(static_cast<size_t>(w * h), filled);
}

int Canvas::index(int x, int y) const {
    return y * width + x;
}

int Canvas::get(int x, int y) const {
    return grid[static_cast<size_t>(index(x, y))];
}

void Canvas::put(int x, int y, int value) {
    grid[static_cast<size_t>(index(x, y))] = value;
}

int Canvas::pixel_count() const {
    return width * height;
}
