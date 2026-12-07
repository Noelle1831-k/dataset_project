#include "app.hpp"

Stats analyticsCompute(const std::vector<Shape *> &items) {
    Stats stats;
    stats.count = 0;
    stats.total = 0;
    stats.mean = 0;
    stats.minimum = 0;
    stats.maximum = 0;
    stats.bx0 = 0;
    stats.by0 = 0;
    stats.bx1 = 0;
    stats.by1 = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        const Shape &shape = *items[i];
        long long area = shapeArea(shape);
        if (stats.count == 0) {
            stats.minimum = area;
            stats.maximum = area;
            stats.bx0 = shape.x;
            stats.by0 = shape.y;
            stats.bx1 = shape.x + shape.w;
            stats.by1 = shape.y + shape.h;
        } else {
            if (area < stats.minimum) {
                stats.minimum = area;
            }
            if (area > stats.maximum) {
                stats.maximum = area;
            }
            if (shape.x < stats.bx0) {
                stats.bx0 = shape.x;
            }
            if (shape.y < stats.by0) {
                stats.by0 = shape.y;
            }
            long long right = shape.x + shape.w;
            long long bottom = shape.y + shape.h;
            if (right > stats.bx1) {
                stats.bx1 = right;
            }
            if (bottom > stats.by1) {
                stats.by1 = bottom;
            }
        }
        stats.total += area;
        stats.count += 1;
    }
    if (stats.count > 0) {
        stats.mean = stats.total / stats.count;
    }
    return stats;
}

std::string cmdStats(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() > 1) {
        return "ERR SYNTAX";
    }
    long long group = 0;
    std::string error = parseGroupArg(tokens, group);
    if (!error.empty()) {
        return "ERR " + error;
    }
    std::vector<Shape *> items = querySelect(state, group);
    Stats stats = analyticsCompute(items);
    return "STATS " + std::to_string(group) + " " + std::to_string(stats.count) + " " +
           std::to_string(stats.total) + " " + std::to_string(stats.mean) + " " +
           std::to_string(stats.minimum) + " " + std::to_string(stats.maximum) + " " +
           std::to_string(stats.bx0) + " " + std::to_string(stats.by0) + " " +
           std::to_string(stats.bx1) + " " + std::to_string(stats.by1);
}
