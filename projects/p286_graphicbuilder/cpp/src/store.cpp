#include "app.hpp"

void init_state(State &state) {
    state.shapes.clear();
    state.history.clear();
}

Shape make_shape(ll id, ll layer, ll x, ll y, ll w, ll h, ll color, ll opacity) {
    Shape shape = {id, layer, x, y, w, h, color, opacity};
    return shape;
}

ll shape_area(const Shape &shape) {
    return shape.w * shape.h;
}

int find_index(const std::vector<Shape> &shapes, ll id) {
    for (std::size_t index = 0; index < shapes.size(); index += 1) {
        if (shapes[index].id == id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Shape *get_shape(std::vector<Shape> &shapes, ll id) {
    int index = find_index(shapes, id);
    if (index < 0) {
        return nullptr;
    }
    return &shapes[static_cast<std::size_t>(index)];
}

void insert_at(std::vector<Shape> &shapes, std::size_t index, const Shape &shape) {
    shapes.insert(shapes.begin() + static_cast<std::ptrdiff_t>(index), shape);
}

void remove_at(std::vector<Shape> &shapes, std::size_t index) {
    shapes.erase(shapes.begin() + static_cast<std::ptrdiff_t>(index));
}
