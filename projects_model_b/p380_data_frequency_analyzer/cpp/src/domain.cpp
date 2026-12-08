#include "common.hpp"

using namespace std;
using namespace engine;

size_t Dataset::count() const {
    return values.size();
}

size_t Dataset::distinct() const {
    map<i64, bool> seen;
    for (i64 value : values) {
        seen[value] = true;
    }
    return seen.size();
}

i64 engine::dom_trunc_div(i64 num, i64 den) {
    if (den <= 0) {
        return 0;
    }
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}
