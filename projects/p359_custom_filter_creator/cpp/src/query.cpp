#include "app.hpp"

std::string handle_query(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &image_id = tokens[1];
    if (!valid_id(image_id)) {
        return "ERR ARG";
    }
    Image *image = find_image(state, image_id);
    if (image == nullptr) {
        return "ERR NOTFOUND";
    }
    Metrics metrics = grid_metrics(image->grid);
    return "OK QUERY " + image_id + " " + std::to_string(image->w) + " " +
           std::to_string(image->h) + " " + std::to_string(metrics.checksum) +
           " " + std::to_string(metrics.mean) + " " +
           std::to_string(metrics.min_value) + " " +
           std::to_string(metrics.max_value) + " " +
           std::to_string(metrics.median);
}

std::string handle_hist(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &image_id = tokens[1];
    if (!valid_id(image_id)) {
        return "ERR ARG";
    }
    long long bins = 0;
    if (!parse_int(tokens[2], bins)) {
        return "ERR ARG";
    }
    if (!in_range(bins, 1, 16)) {
        return "ERR DOMAIN";
    }
    Image *image = find_image(state, image_id);
    if (image == nullptr) {
        return "ERR NOTFOUND";
    }
    int slots = static_cast<int>(bins);
    std::vector<int> counts(static_cast<std::size_t>(slots), 0);
    for (std::size_t index = 0; index < image->grid.size(); index += 1) {
        int value = image->grid[index];
        int slot = value * slots / 256;
        counts[static_cast<std::size_t>(slot)] += 1;
    }
    std::string output = "HIST " + image_id + " " + std::to_string(bins);
    int index = 0;
    while (index < slots) {
        output += "\n" + std::to_string(index) + " " +
                  std::to_string(counts[static_cast<std::size_t>(index)]);
        index += 1;
    }
    return output;
}

std::string handle_preview(State &state, const std::vector<std::string> &tokens) {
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
    std::vector<int> grid = transform_grid(image->grid, image->w, image->h,
                                           *preset);
    Metrics metrics = grid_metrics(grid);
    return "OK PREVIEW " + image_id + " " + filter_id + " " +
           std::to_string(metrics.checksum) + " " + std::to_string(metrics.mean) +
           " " + std::to_string(metrics.min_value) + " " +
           std::to_string(metrics.max_value);
}
