#include "app.hpp"

namespace layout {

State new_state() {
    State state;
    state.grid = 0;
    state.shapes.reserve(MAX_SHAPES);
    return state;
}

int find_index(const std::vector<Shape> &shapes, const std::string &target) {
    int index = 0;
    while (index < static_cast<int>(shapes.size())) {
        if (shapes[static_cast<std::size_t>(index)].id == target) {
            return index;
        }
        index += 1;
    }
    return -1;
}

long long area_of(const Shape &item) {
    long long width = static_cast<long long>(item.w);
    long long height = static_cast<long long>(item.h);
    return width * height;
}

bool bbox_contains(const Shape &item, int x, int y, int w, int h) {
    if (item.x < x || item.y < y) {
        return false;
    }
    if (item.x + item.w > x + w) {
        return false;
    }
    if (item.y + item.h > y + h) {
        return false;
    }
    return true;
}

bool boxes_overlap(const Shape &first, const Shape &second) {
    int left = std::max(first.x, second.x);
    int right = std::min(first.x + first.w, second.x + second.w);
    if (right - left <= 0) {
        return false;
    }
    int top = std::max(first.y, second.y);
    int bottom = std::min(first.y + first.h, second.y + second.h);
    if (bottom - top <= 0) {
        return false;
    }
    return true;
}

}  // namespace layout
