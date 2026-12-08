#include "common.hpp"

using namespace std;
using namespace engine;

int engine::clamp_int(i64 value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return static_cast<int>(value);
}

i64 engine::trunc_div(i64 a, i64 b) {
    if (a >= 0) {
        return a / b;
    }
    return -((-a) / b);
}

vector<unsigned char> engine::generate_pixels(int width, int height, int seed) {
    vector<unsigned char> pixels;
    pixels.reserve(static_cast<size_t>(width * height));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const int value = seed * 37 + y * 53 + x * 71 + x * y * 13;
            pixels.push_back(static_cast<unsigned char>(value & 255));
        }
    }
    return pixels;
}

Image engine::build_image(const string& id, int width, int height, int seed) {
    Image image;
    image.id = id;
    image.w = width;
    image.h = height;
    image.px = generate_pixels(width, height, seed);
    return image;
}

i64 engine::pixel_checksum(const Image& image) {
    i64 total = 0;
    for (size_t index = 0; index < image.px.size(); ++index) {
        total += static_cast<i64>(image.px[index]) * static_cast<i64>((index % 11) + 1);
    }
    return total;
}
