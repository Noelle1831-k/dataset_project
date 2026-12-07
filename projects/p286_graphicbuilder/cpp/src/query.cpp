#include "app.hpp"

std::vector<Shape> collect_layer(const std::vector<Shape> &shapes, ll layer) {
    std::vector<Shape> selected;
    for (const Shape &shape : shapes) {
        if (layer == -1 || shape.layer == layer) {
            selected.push_back(shape);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Shape &left, const Shape &right) {
        return left.id < right.id;
    });
    return selected;
}

std::string format_shape(const Shape &shape) {
    return "SHAPE " + std::to_string(shape.id) + " " + std::to_string(shape.layer) + " " +
        std::to_string(shape.x) + " " + std::to_string(shape.y) + " " +
        std::to_string(shape.w) + " " + std::to_string(shape.h) + " " +
        std::to_string(shape.color) + " " + std::to_string(shape.opacity) + " " +
        std::to_string(shape_area(shape));
}

std::vector<std::string> list_command(State &state, const std::vector<std::string> &args) {
    if (!require_count(args, 1)) {
        return {"ERR SYNTAX"};
    }
    ll layer = 0;
    if (!parse_integer(args[0], layer)) {
        return {"ERR SYNTAX"};
    }
    if (layer != -1 && !within(layer, 0, 9)) {
        return {"ERR DOMAIN"};
    }
    std::vector<Shape> selected = collect_layer(state.shapes, layer);
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(selected.size()));
    for (const Shape &shape : selected) {
        lines.push_back(format_shape(shape));
    }
    return lines;
}
