#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::valid_id(const string &value) {
    if (value.empty() || value.size() > 12) return false;
    for (char ch : value) {
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') return false;
    }
    return true;
}

Layer engine::make_layer(const string &layer_id, i64 width, i64 height, i64 z) {
    Layer layer;
    layer.layer_id = layer_id;
    layer.width = width;
    layer.height = height;
    layer.z = z;
    layer.status = STATUS_ACTIVE;
    return layer;
}

Layer engine::clone_layer(const Layer &layer) {
    return layer;
}

i64 engine::clip_area(i64 x, i64 y, i64 width, i64 height, i64 size) {
    const i64 half = size / 2;
    const i64 left = x - half;
    const i64 top = y - half;
    const i64 right = left + size;
    const i64 bottom = top + size;
    const i64 x0 = max<i64>(0, left);
    const i64 x1 = min<i64>(width, right);
    const i64 y0 = max<i64>(0, top);
    const i64 y1 = min<i64>(height, bottom);
    if (x1 <= x0 || y1 <= y0) return 0;
    return (x1 - x0) * (y1 - y0);
}

i64 engine::ink_from_area(i64 area, i64 opacity) {
    return (area * opacity) / 100;
}
