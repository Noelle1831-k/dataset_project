#include "common.hpp"

#include <cstdio>
#include <string>

using namespace std;
using namespace engine;

namespace {

i64 channel_value(const string &hex, size_t offset) {
    return static_cast<i64>(stoi(hex.substr(offset, 2), nullptr, 16));
}

string format_complement(i64 r, i64 g, i64 b) {
    char buffer[8];
    snprintf(buffer, sizeof(buffer), "%02X%02X%02X",
             static_cast<int>(255 - r), static_cast<int>(255 - g),
             static_cast<int>(255 - b));
    return string(buffer);
}

}  // namespace

Color engine::dom_build_color(const string &hex, i64 weight) {
    Color color;
    color.hex = hex;
    color.weight = weight;
    color.r = channel_value(hex, 0);
    color.g = channel_value(hex, 2);
    color.b = channel_value(hex, 4);
    color.lum = (color.r * 299 + color.g * 587 + color.b * 114) / 1000;
    color.bucket = (color.r * 3 + color.g * 5 + color.b * 7) % 16;
    color.complement = format_complement(color.r, color.g, color.b);
    return color;
}

bool engine::dom_weight_in_range(i64 weight) {
    return weight >= MIN_WEIGHT && weight <= MAX_WEIGHT;
}

string engine::dom_color_label(const Color &color) {
    return color.hex + ":" + to_string(color.weight);
}

string engine::dom_color_triplet(const Color &color) {
    return color.hex + ":" + to_string(color.weight) + ":" + color.complement;
}
