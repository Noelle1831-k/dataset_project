#include "common.h"

int64_t dom_clamp(int64_t value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

int64_t dom_scale_signed(int64_t value, int64_t basis_points) {
    int64_t product = value * basis_points;
    if (product >= 0) {
        return product / SCALE_BP;
    }
    return -((-product + SCALE_BP - 1) / SCALE_BP);
}

void dom_layer_effect(const Filter *preset, int64_t mix_bp, int64_t effect[3]) {
    int64_t factor = preset->strength_bp * mix_bp / SCALE_BP;
    effect[0] = dom_scale_signed(preset->r_shift, factor);
    effect[1] = dom_scale_signed(preset->g_shift, factor);
    effect[2] = dom_scale_signed(preset->b_shift, factor);
}

void dom_compose_color(const Image *image, const Filter *presets, int preset_count,
                       int64_t color[3]) {
    int64_t red = image->r;
    int64_t green = image->g;
    int64_t blue = image->b;
    for (int i = 0; i < image->layer_count; ++i) {
        const Layer *layer = &image->layers[i];
        const Filter *preset = NULL;
        for (int j = 0; j < preset_count; ++j) {
            if (strcmp(presets[j].filter_id, layer->filter_id) == 0) {
                preset = &presets[j];
                break;
            }
        }
        if (preset == NULL) {
            continue;
        }
        int64_t effect[3];
        dom_layer_effect(preset, layer->mix_bp, effect);
        red += effect[0];
        green += effect[1];
        blue += effect[2];
    }
    color[0] = dom_clamp(red);
    color[1] = dom_clamp(green);
    color[2] = dom_clamp(blue);
}

int64_t dom_luma(int64_t red, int64_t green, int64_t blue) {
    return (299 * red + 587 * green + 114 * blue) / 1000;
}

Filter dom_clone_filter(const Filter *source) {
    return *source;
}

Image dom_clone_image(const Image *source) {
    return *source;
}
