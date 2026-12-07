#include "common.hpp"

namespace engine {

Photo Photo::clone() const {
    return Photo{id, name, colors, total};
}

void Photo::add_samples(const std::string &code, i64 amount) {
    colors[code] += amount;
    total += amount;
}

i64 luminance(const std::string &code) {
    Rgb rgb = hex_rgb(code);
    return static_cast<i64>((299 * rgb.r + 587 * rgb.g + 114 * rgb.b) / 1000);
}

int hue(const std::string &code) {
    Rgb rgb = hex_rgb(code);
    int high = std::max(rgb.r, std::max(rgb.g, rgb.b));
    int low = std::min(rgb.r, std::min(rgb.g, rgb.b));
    int delta = high - low;
    if (delta == 0) return 0;
    int result;
    if (high == rgb.r) {
        int num = rgb.g - rgb.b;
        if (num < 0) num += 6 * delta;
        result = static_cast<int>((static_cast<i64>(num) * 60) / delta);
    } else if (high == rgb.g) {
        result = static_cast<int>((static_cast<i64>(rgb.b - rgb.r + 2 * delta) * 60) / delta);
    } else {
        result = static_cast<int>((static_cast<i64>(rgb.r - rgb.g + 4 * delta) * 60) / delta);
    }
    return result >= 360 ? 0 : result;
}

std::string complement(const std::string &code) {
    Rgb rgb = hex_rgb(code);
    std::string result;
    for (int channel : {rgb.r, rgb.g, rgb.b}) {
        int value = 255 - channel;
        int high = value / 16;
        int low = value % 16;
        result.push_back(static_cast<char>(high < 10 ? '0' + high : 'A' + high - 10));
        result.push_back(static_cast<char>(low < 10 ? '0' + low : 'A' + low - 10));
    }
    return result;
}

bool valid_mode(const std::string &mode) {
    return mode == "dominant" || mode == "complementary";
}

} // namespace engine
