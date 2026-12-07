#include "common.hpp"

using namespace std;
using namespace engine;

Sample engine::make_sample(const string &ident, const string &label, i64 x, i64 y) {
    Sample sample;
    sample.ident = ident;
    sample.label = label;
    sample.x = x;
    sample.y = y;
    return sample;
}

i64 engine::trunc_div(i64 total, i64 count) {
    if (count == 0) {
        return 0;
    }
    i64 magnitude = std::llabs(total) / std::llabs(count);
    return total >= 0 ? magnitude : -magnitude;
}

Centroid engine::centroid_of(const vector<Sample> &samples) {
    Centroid centroid;
    if (samples.empty()) {
        return centroid;
    }
    i64 sum_x = 0;
    i64 sum_y = 0;
    for (const Sample &item : samples) {
        sum_x += item.x;
        sum_y += item.y;
    }
    i64 size = static_cast<i64>(samples.size());
    centroid.x = trunc_div(sum_x, size);
    centroid.y = trunc_div(sum_y, size);
    return centroid;
}

i64 engine::squared_distance(i64 x1, i64 y1, i64 x2, i64 y2) {
    i64 dx = x1 - x2;
    i64 dy = y1 - y2;
    return dx * dx + dy * dy;
}
