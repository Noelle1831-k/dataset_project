#include "app.hpp"

long long shapeArea(const Shape &shape) {
    if (shape.type == "rect") {
        return shape.w * shape.h;
    }
    if (shape.type == "tri") {
        return (shape.w * shape.h) / 2;
    }
    if (shape.type == "poly") {
        return (shape.w * shape.h * 3) / 4;
    }
    long long radius = (shape.w + 1) / 2;
    return 3 * radius * radius;
}

Shape makeShape(long long sid, const std::string &kind, long long x, long long y,
                long long w, long long h, long long color, long long seq) {
    Shape shape;
    shape.id = sid;
    shape.type = kind;
    shape.x = x;
    shape.y = y;
    shape.w = w;
    shape.h = h;
    shape.color = color;
    shape.group = 0;
    shape.seq = seq;
    return shape;
}

State initState() {
    State state;
    state.sequence = 0;
    return state;
}

bool storeAdd(State &state, const Shape &shape) {
    state.shapes[shape.id] = shape;
    state.sequence += 1;
    if (state.sequence <= 0) {
        state.sequence = 1;
    }
    return true;
}

Shape *findShape(State &state, long long sid) {
    std::map<long long, Shape>::iterator it = state.shapes.find(sid);
    if (it == state.shapes.end()) {
        return NULL;
    }
    return &it->second;
}

static bool shapeOrder(const Shape *a, const Shape *b) {
    if (a->seq != b->seq) {
        return a->seq < b->seq;
    }
    return a->id < b->id;
}

std::vector<Shape *> allShapes(State &state) {
    std::vector<Shape *> items;
    std::map<long long, Shape>::iterator it;
    for (it = state.shapes.begin(); it != state.shapes.end(); ++it) {
        items.push_back(&it->second);
    }
    std::sort(items.begin(), items.end(), shapeOrder);
    return items;
}

std::map<long long, Shape> snapshotShapes(const State &state) {
    std::map<long long, Shape> frame;
    std::map<long long, Shape>::const_iterator it;
    for (it = state.shapes.begin(); it != state.shapes.end(); ++it) {
        frame[it->first] = it->second;
    }
    return frame;
}

void restoreShapes(State &state, const std::map<long long, Shape> &frame) {
    state.shapes.clear();
    std::map<long long, Shape>::const_iterator it;
    for (it = frame.begin(); it != frame.end(); ++it) {
        state.shapes[it->first] = it->second;
    }
}
