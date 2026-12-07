#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {

bool swatch_order(const Color &left, const Color &right) {
    if (left.weight != right.weight) {
        return left.weight > right.weight;
    }
    if (left.lum != right.lum) {
        return left.lum > right.lum;
    }
    return left.hex < right.hex;
}

}  // namespace

vector<Color> engine::srch_ordered(const vector<Color> &colors) {
    vector<Color> ordered = colors;
    sort(ordered.begin(), ordered.end(), swatch_order);
    return ordered;
}

vector<Color> engine::srch_filter(const vector<Color> &colors, i64 minimum,
                                  i64 bucket) {
    vector<Color> matched;
    for (const Color &color : colors) {
        if (color.weight < minimum) {
            continue;
        }
        if (bucket >= 0 && color.bucket != bucket) {
            continue;
        }
        matched.push_back(color);
    }
    return srch_ordered(matched);
}

vector<Color> engine::srch_top(const vector<Color> &colors, i64 count) {
    if (count <= 0) {
        return vector<Color>();
    }
    vector<Color> ordered = srch_ordered(colors);
    if (static_cast<size_t>(count) < ordered.size()) {
        ordered.resize(static_cast<size_t>(count));
    }
    return ordered;
}

vector<i64> engine::srch_bucket_histogram(const vector<Color> &colors) {
    vector<i64> histogram(16, 0);
    for (const Color &color : colors) {
        histogram[static_cast<size_t>(color.bucket)] += 1;
    }
    return histogram;
}
