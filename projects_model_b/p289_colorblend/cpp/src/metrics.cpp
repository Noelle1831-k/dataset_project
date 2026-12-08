#include "common.hpp"

using namespace std;
using namespace engine;

MetricBundle engine::met_evaluate(vector<i64> values) {
    MetricBundle bundle;
    bundle.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return bundle;
    }
    i64 total = 0;
    for (i64 value : values) total += value;
    bundle.mean = total / bundle.count;
    sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        bundle.median = values[middle];
    } else {
        bundle.median = (values[middle - 1] + values[middle]) / 2;
    }
    std::size_t rank = static_cast<std::size_t>((9 * bundle.count + 9) / 10);
    bundle.p90 = values[rank - 1];
    for (i64 value : values) {
        if (value > bundle.mean * 2) ++bundle.outliers;
    }
    return bundle;
}

string engine::met_render_aggregate(const MetricBundle &bundle) {
    return "REPORT count=" + to_string(bundle.count) +
           " mean_opacity=" + to_string(bundle.mean) +
           " median_opacity=" + to_string(bundle.median) +
           " p90_opacity=" + to_string(bundle.p90) +
           " outliers=" + to_string(bundle.outliers);
}

string engine::met_render_entity(const Entity &entity, const string &alert) {
    return "REPORT id=" + entity.ident + " color=" + entity.color +
           " opacity=" + to_string(entity.opacity) +
           " position=" + to_string(entity.position) +
           " direction=" + entity.direction +
           " strength=" + to_string(dom_strength(entity)) +
           " alert=" + alert;
}
