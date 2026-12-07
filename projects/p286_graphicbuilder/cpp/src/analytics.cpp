#include "app.hpp"

std::vector<ll> compute_stats(const std::vector<Shape> &shapes) {
    if (shapes.empty()) {
        return {0, 0, 0, 0, 0, 0, 0};
    }
    ll total_area = 0;
    ll total_opacity = 0;
    ll min_x = shapes[0].x;
    ll min_y = shapes[0].y;
    ll max_right = shapes[0].x + shapes[0].w;
    ll max_bottom = shapes[0].y + shapes[0].h;
    for (const Shape &shape : shapes) {
        total_area += shape.w * shape.h;
        total_opacity += shape.opacity;
        ll left = shape.x;
        ll top = shape.y;
        ll right = left + shape.w;
        ll bottom = top + shape.h;
        if (left < min_x) {
            min_x = left;
        }
        if (top < min_y) {
            min_y = top;
        }
        if (right > max_right) {
            max_right = right;
        }
        if (bottom > max_bottom) {
            max_bottom = bottom;
        }
    }
    ll count = static_cast<ll>(shapes.size());
    ll bbox_w = max_right - min_x;
    ll bbox_h = max_bottom - min_y;
    ll mean_opacity = total_opacity / count;
    return {count, total_area, min_x, min_y, bbox_w, bbox_h, mean_opacity};
}

std::string stats_command(State &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR SYNTAX";
    }
    std::vector<ll> values = compute_stats(state.shapes);
    std::string result = "STATS";
    for (ll value : values) {
        result += " " + std::to_string(value);
    }
    return result;
}
