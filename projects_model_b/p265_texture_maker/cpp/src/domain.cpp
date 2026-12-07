#include "common.hpp"
using namespace engine;

i64 engine::hash32(int x, int y, i64 seed, int salt) {
    std::uint32_t n = static_cast<std::uint32_t>(
        static_cast<std::uint64_t>(x) * 374761393ULL
        + static_cast<std::uint64_t>(y) * 668265263ULL
        + static_cast<std::uint64_t>(seed) * 1442695041ULL
        + static_cast<std::uint64_t>(salt) * 2246822519ULL);
    n = static_cast<std::uint32_t>((n ^ (n >> 13)) * 1274126177U);
    return static_cast<i64>(n ^ (n >> 16));
}

int engine::clamp8(i64 value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return static_cast<int>(value);
}

Texture engine::createTexture(const std::string& ident, int width, int height, i64 seed) {
    Texture texture;
    texture.ident = ident;
    texture.width = width;
    texture.height = height;
    texture.seed = seed;
    texture.grid.reserve(static_cast<std::size_t>(width * height));
    int y = 0;
    while (y < height) {
        for (int x = 0; x < width; ++x) {
            texture.grid.push_back(static_cast<int>(hash32(x, y, seed, 3) % 256));
        }
        ++y;
    }
    return texture;
}

i64 engine::checksum(const Texture& texture) {
    i64 total = 0;
    for (int y = 0; y < texture.height; ++y) {
        for (int x = 0; x < texture.width; ++x) {
            total += static_cast<i64>(texture.pixel(x, y)) * ((x + 1) * (y + 3) + 1);
        }
    }
    return total;
}

i64 engine::edgeError(const Texture& texture) {
    i64 total = 0;
    for (int y = 0; y < texture.height; ++y) {
        total += std::abs(texture.pixel(0, y) - texture.pixel(texture.width - 1, y));
    }
    int x = 0;
    while (x < texture.width) {
        total += std::abs(texture.pixel(x, 0) - texture.pixel(x, texture.height - 1));
        ++x;
    }
    return total;
}
