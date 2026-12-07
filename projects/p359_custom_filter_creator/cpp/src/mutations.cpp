#include "app.hpp"

std::vector<int> transform_grid(const std::vector<int> &grid, int width,
                                int height, const Filter &preset) {
    std::size_t count = grid.size();
    std::vector<int> stage(count, 0);
    for (std::size_t index = 0; index < count; index += 1) {
        stage[index] = clamp_pixel(static_cast<long long>(grid[index]) +
                                   preset.brightness);
    }
    long long factor = 100LL + preset.contrast;
    for (std::size_t index = 0; index < count; index += 1) {
        long long delta = (static_cast<long long>(stage[index]) - 128LL) * factor;
        stage[index] = clamp_pixel(128LL + trunc_div(delta, 100LL));
    }
    long long total = grid_sum(stage);
    long long mean = count > 0 ? total / static_cast<long long>(count) : 0;
    long long saturation = preset.saturation;
    for (std::size_t index = 0; index < count; index += 1) {
        long long delta = (static_cast<long long>(stage[index]) - mean) * saturation;
        stage[index] = clamp_pixel(mean + trunc_div(delta, 100LL));
    }
    int radius = preset.blur;
    if (radius <= 0) {
        return stage;
    }
    std::vector<int> result(count, 0);
    for (int y = 0; y < height; y += 1) {
        int y0 = std::max(0, y - radius);
        int y1 = std::min(height - 1, y + radius);
        for (int x = 0; x < width; x += 1) {
            int x0 = std::max(0, x - radius);
            int x1 = std::min(width - 1, x + radius);
            long long acc = 0;
            int cnt = 0;
            for (int yy = y0; yy <= y1; yy += 1) {
                int base = yy * width;
                for (int xx = x0; xx <= x1; xx += 1) {
                    acc += stage[static_cast<std::size_t>(base + xx)];
                    cnt += 1;
                }
            }
            result[static_cast<std::size_t>(y * width + x)] =
                static_cast<int>(acc / cnt);
        }
    }
    return result;
}

std::string handle_image(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    const std::string &image_id = tokens[1];
    if (!valid_id(image_id)) {
        return "ERR ARG";
    }
    long long width = 0;
    long long height = 0;
    long long seed = 0;
    if (!parse_int(tokens[2], width) || !parse_int(tokens[3], height) ||
        !parse_int(tokens[4], seed)) {
        return "ERR ARG";
    }
    if (!in_range(width, 1, 64) || !in_range(height, 1, 64)) {
        return "ERR DOMAIN";
    }
    if (width * height > MAX_PIXELS) {
        return "ERR DOMAIN";
    }
    if (!in_range(seed, 0, SEED_MAX)) {
        return "ERR DOMAIN";
    }
    if (find_image(state, image_id) != nullptr) {
        return "ERR EXISTS";
    }
    if (static_cast<int>(state.images.size()) >= MAX_IMAGES) {
        return "ERR CAPACITY";
    }
    std::vector<int> grid = gen_grid(static_cast<int>(width),
                                     static_cast<int>(height), seed);
    add_image(state, image_id, static_cast<int>(width),
              static_cast<int>(height), grid);
    record_image(state, image_id);
    return "OK IMAGE " + image_id + " " + std::to_string(width) + " " +
           std::to_string(height) + " " + std::to_string(grid_checksum(grid));
}

std::string handle_filter(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR SYNTAX";
    }
    const std::string &filter_id = tokens[1];
    if (!valid_id(filter_id)) {
        return "ERR ARG";
    }
    long long values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; index += 1) {
        if (!parse_int(tokens[static_cast<std::size_t>(index + 2)],
                       values[index])) {
            return "ERR ARG";
        }
    }
    if (!in_range(values[0], -100, 100)) {
        return "ERR DOMAIN";
    }
    if (!in_range(values[1], -100, 100)) {
        return "ERR DOMAIN";
    }
    if (!in_range(values[2], 0, 200)) {
        return "ERR DOMAIN";
    }
    if (!in_range(values[3], 0, 5)) {
        return "ERR DOMAIN";
    }
    if (find_filter(state, filter_id) != nullptr) {
        return "ERR EXISTS";
    }
    if (static_cast<int>(state.filters.size()) >= MAX_FILTERS) {
        return "ERR CAPACITY";
    }
    add_filter(state, filter_id, static_cast<int>(values[0]),
               static_cast<int>(values[1]), static_cast<int>(values[2]),
               static_cast<int>(values[3]));
    record_filter(state, filter_id);
    return "OK FILTER " + filter_id + " " + std::to_string(values[0]) + " " +
           std::to_string(values[1]) + " " + std::to_string(values[2]) + " " +
           std::to_string(values[3]);
}

std::string handle_apply(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &image_id = tokens[1];
    const std::string &filter_id = tokens[2];
    if (!valid_id(image_id) || !valid_id(filter_id)) {
        return "ERR ARG";
    }
    Image *image = find_image(state, image_id);
    if (image == nullptr) {
        return "ERR NOTFOUND";
    }
    Filter *preset = find_filter(state, filter_id);
    if (preset == nullptr) {
        return "ERR NOTFOUND";
    }
    std::vector<int> old_grid = image->grid;
    std::vector<int> new_grid = transform_grid(old_grid, image->w, image->h,
                                               *preset);
    record_apply(state, image_id, old_grid);
    image->grid = new_grid;
    state.applies += 1;
    Metrics metrics = grid_metrics(new_grid);
    return "OK APPLY " + image_id + " " + filter_id + " " +
           std::to_string(metrics.checksum) + " " + std::to_string(metrics.mean) +
           " " + std::to_string(metrics.min_value) + " " +
           std::to_string(metrics.max_value);
}
