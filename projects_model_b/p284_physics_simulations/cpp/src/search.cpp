#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::passes(const Body &body, const FilterSpec &spec) {
    for (const string &name : vector<string>{"mass", "x", "v", "q"}) {
        i64 value = name == "mass" ? body.mass : name == "x" ? body.x : name == "v" ? body.v : body.q;
        auto lower = spec.bounds.find(name + "_min");
        auto upper = spec.bounds.find(name + "_max");
        if (lower != spec.bounds.end() && value < lower->second) return false;
        if (upper != spec.bounds.end() && value > upper->second) return false;
    }
    return true;
}

i64 engine::criterion(const Body &body, const string &sort_key) {
    if (sort_key == "ke") return body.energy();
    if (sort_key == "mass") return body.mass;
    if (sort_key == "x") return body.x;
    if (sort_key == "v") return body.v;
    return 0;
}

Ranked engine::select_bodies(const vector<Body> &bodies, const FilterSpec &spec,
                             const string &sort_key, bool descending, i64 limit) {
    Ranked ranked;
    for (const Body &body : bodies) {
        if (passes(body, spec)) ranked.visible.push_back(body);
    }
    ranked.matched = static_cast<i64>(ranked.visible.size());
    stable_sort(ranked.visible.begin(), ranked.visible.end(),
                [](const Body &left, const Body &right) { return left.ident < right.ident; });
    if (sort_key == "id") {
        stable_sort(ranked.visible.begin(), ranked.visible.end(),
                    [descending](const Body &left, const Body &right) {
                        return descending ? left.ident > right.ident : left.ident < right.ident;
                    });
    } else {
        stable_sort(ranked.visible.begin(), ranked.visible.end(),
                    [sort_key, descending](const Body &left, const Body &right) {
                        i64 a = criterion(left, sort_key);
                        i64 b = criterion(right, sort_key);
                        return descending ? a > b : a < b;
                    });
    }
    size_t take = min(static_cast<size_t>(limit), ranked.visible.size());
    ranked.visible.resize(take);
    return ranked;
}
