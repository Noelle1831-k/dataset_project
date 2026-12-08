#include "common.hpp"
using namespace std;
using namespace engine;

const int MAX_DIMENSION = 4096;
const int MAX_FILL = 10000;
const i64 MAX_ID = 1000000000LL;

i64 engine::areaOf(const Shape& shape) {
    return shape.width * shape.height;
}

Shape engine::cloneShape(const Shape& shape) {
    return Shape{shape.id, shape.kind, shape.width, shape.height, shape.fill};
}

bool engine::validateId(i64 value) {
    return value >= 1 && value <= MAX_ID;
}

bool engine::validateKind(const string& kind) {
    return kind == "rect" || kind == "ellipse" || kind == "path";
}

bool engine::validateField(const string& field) {
    return field == "w" || field == "h" || field == "fill";
}

bool engine::validateValue(const string& field, i64 value) {
    if (field == "w" || field == "h") {
        return value >= 1 && value <= MAX_DIMENSION;
    }
    return value >= 0 && value <= MAX_FILL;
}

bool engine::buildShape(i64 id, const string& kind, i64 width, i64 height,
                        i64 fill, Shape& out) {
    if (!validateId(id) || !validateKind(kind)) return false;
    if (!validateValue("w", width) || !validateValue("h", height)) return false;
    if (!validateValue("fill", fill)) return false;
    out = Shape{id, kind, width, height, fill};
    return true;
}

string engine::shapeLine(const Shape& shape) {
    return "SHAPE id=" + to_string(shape.id) + " kind=" + shape.kind +
        " w=" + to_string(shape.width) + " h=" + to_string(shape.height) +
        " fill=" + to_string(shape.fill) + " area=" + to_string(areaOf(shape));
}
