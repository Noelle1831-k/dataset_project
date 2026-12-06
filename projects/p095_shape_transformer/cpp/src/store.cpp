#include "app.hpp"

State newState(ll width, ll height) {
    State state;
    state.cw = width;
    state.ch = height;
    return state;
}

int findIndex(const State &state, const std::string &id) {
    for (std::size_t i = 0; i < state.shapes.size(); i += 1) {
        if (state.shapes[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

ll shapeArea(const Shape &shape) {
    ll base = shape.w * shape.h;
    if (shape.kind == "rect") {
        return base;
    }
    if (shape.kind == "tri") {
        return (base + 1) / 2;
    }
    return (3 * base) / 4;
}

void refreshArea(Shape &shape) {
    shape.area = shapeArea(shape);
}

bool addShape(State &state, Shape shape) {
    if (static_cast<int>(state.shapes.size()) >= MAX_SHAPES) {
        return false;
    }
    refreshArea(shape);
    state.shapes.push_back(shape);
    return true;
}

Shape removeAt(State &state, int index) {
    Shape removed = state.shapes[static_cast<std::size_t>(index)];
    state.shapes.erase(state.shapes.begin() + index);
    return removed;
}

int countKind(const State &state, const std::string &kind) {
    int total = 0;
    for (std::size_t i = 0; i < state.shapes.size(); i += 1) {
        if (state.shapes[i].kind == kind) {
            total += 1;
        }
    }
    return total;
}

int kindIndex(const std::string &kind) {
    std::string kinds[3] = {"rect", "circle", "tri"};
    for (int i = 0; i < 3; i += 1) {
        if (kinds[i] == kind) {
            return i;
        }
    }
    return -1;
}
