#include "app.hpp"

void init_state(State &state) {
    state.images.clear();
    state.filters.clear();
    state.history.clear();
    state.applies = 0;
    state.undos = 0;
}

Image *find_image(State &state, const std::string &image_id) {
    for (std::size_t index = 0; index < state.images.size(); index += 1) {
        if (state.images[index].id == image_id) {
            return &state.images[index];
        }
    }
    return nullptr;
}

Filter *find_filter(State &state, const std::string &filter_id) {
    for (std::size_t index = 0; index < state.filters.size(); index += 1) {
        if (state.filters[index].id == filter_id) {
            return &state.filters[index];
        }
    }
    return nullptr;
}

void add_image(State &state, const std::string &image_id, int width, int height,
               const std::vector<int> &grid) {
    Image image;
    image.id = image_id;
    image.w = width;
    image.h = height;
    image.grid = grid;
    state.images.push_back(image);
}

void add_filter(State &state, const std::string &filter_id, int brightness,
                int contrast, int saturation, int blur) {
    Filter preset;
    preset.id = filter_id;
    preset.brightness = brightness;
    preset.contrast = contrast;
    preset.saturation = saturation;
    preset.blur = blur;
    state.filters.push_back(preset);
}

void remove_image(State &state, const std::string &image_id) {
    for (std::size_t index = 0; index < state.images.size(); index += 1) {
        if (state.images[index].id == image_id) {
            state.images.erase(state.images.begin() + static_cast<int>(index));
            return;
        }
    }
}

void remove_filter(State &state, const std::string &filter_id) {
    for (std::size_t index = 0; index < state.filters.size(); index += 1) {
        if (state.filters[index].id == filter_id) {
            state.filters.erase(state.filters.begin() + static_cast<int>(index));
            return;
        }
    }
}

std::vector<int> gen_grid(int width, int height, long long seed) {
    long long state = seed % (LCG_MOD - 1) + 1;
    int total = width * height;
    std::vector<int> grid;
    grid.reserve(static_cast<std::size_t>(total));
    int step = 0;
    while (step < total) {
        state = (state * LCG_MUL) % LCG_MOD;
        grid.push_back(static_cast<int>(state % 256));
        step += 1;
    }
    return grid;
}
