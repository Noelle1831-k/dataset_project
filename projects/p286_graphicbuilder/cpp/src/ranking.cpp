#include "app.hpp"

std::vector<Shape> ranked_shapes(const std::vector<Shape> &shapes, ll count) {
    std::vector<Shape> ordered = shapes;
    std::sort(ordered.begin(), ordered.end(), [](const Shape &left, const Shape &right) {
        ll left_area = shape_area(left);
        ll right_area = shape_area(right);
        if (left_area != right_area) {
            return left_area > right_area;
        }
        return left.id < right.id;
    });
    if (count < 0) {
        return {};
    }
    std::size_t limit = static_cast<std::size_t>(count);
    if (limit > ordered.size()) {
        limit = ordered.size();
    }
    ordered.resize(limit);
    return ordered;
}

std::vector<std::string> top_command(State &state, const std::vector<std::string> &args) {
    if (!require_count(args, 1)) {
        return {"ERR SYNTAX"};
    }
    ll requested = 0;
    if (!parse_integer(args[0], requested)) {
        return {"ERR SYNTAX"};
    }
    if (requested < 0) {
        return {"ERR DOMAIN"};
    }
    std::vector<Shape> selected = ranked_shapes(state.shapes, requested);
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(selected.size()));
    ll position = 0;
    for (const Shape &shape : selected) {
        position += 1;
        lines.push_back("RANK " + std::to_string(position) + " " +
            std::to_string(shape.id) + " " + std::to_string(shape_area(shape)));
    }
    return lines;
}
