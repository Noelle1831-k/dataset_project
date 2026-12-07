#include "common.hpp"
using namespace std;
using namespace engine;

i64 Body::energy() const {
    return mass * v * v / 1000;
}

Body engine::make_body(const string &ident, i64 mass, i64 x, i64 v, i64 q) {
    if (ident.empty()) fail(Status::BadArg, "empty identifier");
    Body body;
    body.ident = ident;
    body.mass = mass;
    body.x = x;
    body.v = v;
    body.q = q;
    FieldBounds mass_bounds = bounds_for("mass");
    FieldBounds x_bounds = bounds_for("x");
    FieldBounds v_bounds = bounds_for("v");
    FieldBounds q_bounds = bounds_for("q");
    if (mass < mass_bounds.low || mass > mass_bounds.high ||
        x < x_bounds.low || x > x_bounds.high ||
        v < v_bounds.low || v > v_bounds.high ||
        q < q_bounds.low || q > q_bounds.high) {
        fail(Status::BadArg, "field out of range");
    }
    return body;
}

Body engine::update_body(const Body &body, const map<string, i64> &changes) {
    if (changes.empty()) fail(Status::BadArg, "no update fields");
    Body revised = body;
    for (const auto &entry : changes) {
        FieldBounds bounds = bounds_for(entry.first);
        if (entry.second < bounds.low || entry.second > bounds.high)
            fail(Status::BadArg, "field out of range");
        if (entry.first == "mass") revised.mass = entry.second;
        else if (entry.first == "x") revised.x = entry.second;
        else if (entry.first == "v") revised.v = entry.second;
        else revised.q = entry.second;
    }
    return revised;
}

void engine::check_evolved(i64 x, i64 v) {
    i64 abs_v = v < 0 ? -v : v;
    i64 abs_x = x < 0 ? -x : x;
    if (abs_v > SAFE_V || abs_x > SAFE_X) fail(Status::Range, "step state range");
}
