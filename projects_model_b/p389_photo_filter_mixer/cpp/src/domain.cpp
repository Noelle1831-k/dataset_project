#include "common.hpp"

namespace engine {

using namespace std;
using i64 = long long;

i64 clamp_channel(i64 value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

i64 scale_signed(i64 value, i64 basis_points) {
    i64 product = value * basis_points;
    if (product >= 0) {
        return product / SCALE;
    }
    return -((-product + SCALE - 1) / SCALE);
}

array<i64, 3> layer_effect(const Filter &preset, i64 mix_bp) {
    i64 factor = preset.strength_bp * mix_bp / SCALE;
    return {scale_signed(preset.r_shift, factor),
            scale_signed(preset.g_shift, factor),
            scale_signed(preset.b_shift, factor)};
}

array<i64, 3> compose_color(const Image &image,
                            const unordered_map<string, Filter> &presets) {
    i64 red = image.r;
    i64 green = image.g;
    i64 blue = image.b;
    for (const Layer &layer : image.layers) {
        auto found = presets.find(layer.filter_id);
        if (found == presets.end()) {
            continue;
        }
        array<i64, 3> effect = layer_effect(found->second, layer.mix_bp);
        red += effect[0];
        green += effect[1];
        blue += effect[2];
    }
    return {clamp_channel(red), clamp_channel(green), clamp_channel(blue)};
}

i64 luma_of(i64 red, i64 green, i64 blue) {
    return (299 * red + 587 * green + 114 * blue) / 1000;
}

Filter clone_filter(const Filter &source) {
    return source;
}

Image clone_image(const Image &source) {
    return source;
}

}  // namespace engine
