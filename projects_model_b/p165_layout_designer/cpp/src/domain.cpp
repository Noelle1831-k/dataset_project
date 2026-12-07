#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 checked_int(const Fields &fields, const string &key, i64 low, i64 high) {
    auto it = fields.find(key);
    if (it == fields.end()) fail(Status::BadArg);
    i64 number = parse_int(it->second);
    if (number < low || number > high) fail(Status::BadArg);
    return number;
}

} // namespace

namespace engine {

string Element::row() const {
    return "ROW id=" + eid + " kind=" + kind + " x=" + to_string(x) + " y=" + to_string(y) +
           " w=" + to_string(w) + " h=" + to_string(h) + " layer=" + to_string(layer) +
           " area=" + to_string(area());
}

Element build_element(const Fields &fields) {
    check_keys(fields, {"id", "kind", "x", "y", "w", "h", "layer"});
    Element element;
    element.eid = parse_id(fields.at("id"));
    element.kind = parse_kind(fields.at("kind"));
    element.x = checked_int(fields, "x", 0, 9999);
    element.y = checked_int(fields, "y", 0, 9999);
    element.w = checked_int(fields, "w", 1, 9999);
    element.h = checked_int(fields, "h", 1, 9999);
    element.layer = checked_int(fields, "layer", 0, 99);
    return element;
}

Element update_element(const Element &element, const Fields &fields) {
    check_keys(fields, {}, {"kind", "x", "y", "w", "h", "layer"});
    if (fields.empty()) fail(Status::BadArg);
    Element next = element;
    if (fields.count("kind")) next.kind = parse_kind(fields.at("kind"));
    if (fields.count("x")) next.x = checked_int(fields, "x", 0, 9999);
    if (fields.count("y")) next.y = checked_int(fields, "y", 0, 9999);
    if (fields.count("w")) next.w = checked_int(fields, "w", 1, 9999);
    if (fields.count("h")) next.h = checked_int(fields, "h", 1, 9999);
    if (fields.count("layer")) next.layer = checked_int(fields, "layer", 0, 99);
    return next;
}

i64 overlap_area(const Element &left, const Element &right_item) {
    i64 width = min(left.right(), right_item.right()) - max(left.x, right_item.x);
    i64 height = min(left.bottom(), right_item.bottom()) - max(left.y, right_item.y);
    if (width <= 0 || height <= 0) return 0;
    return width * height;
}

} // namespace engine
