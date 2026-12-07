#include "common.hpp"

using namespace std;
using namespace engine;

Metrics engine::compute_metrics(const Template& layout, const vector<Photo>& photos) {
    vector<i64> values;
    for (const Photo& photo : photos) {
        values.push_back(photo_area(photo));
    }
    sort(values.begin(), values.end());
    Metrics metrics;
    metrics.count = static_cast<i64>(values.size());
    for (i64 value : values) {
        metrics.area += value;
    }
    i64 canvas = canvas_area(layout);
    metrics.coverage_bp = metrics.area * 10000 / canvas;
    metrics.mean_area = metrics.count > 0 ? metrics.area / metrics.count : 0;
    if (!values.empty()) {
        size_t middle = values.size() / 2;
        if (values.size() % 2 == 1) {
            metrics.median_area = values[middle];
        } else {
            metrics.median_area = (values[middle - 1] + values[middle]) / 2;
        }
        i64 rank = (9 * metrics.count + 9) / 10;
        size_t index = static_cast<size_t>(max<i64>(0, rank - 1));
        metrics.p90_area = values[index];
        for (i64 value : values) {
            if (value * metrics.count > 2 * metrics.area) {
                metrics.outliers += 1;
            }
        }
    }
    for (const Photo& photo : photos) {
        metrics.border_sum += photo.border;
    }
    return metrics;
}

string engine::render_report(const Template& layout, const vector<Photo>& photos) {
    Metrics metrics = compute_metrics(layout, photos);
    return "SUMMARY template=" + layout.id + " count=" + to_string(metrics.count) +
           " area=" + to_string(metrics.area) +
           " coverage_bp=" + to_string(metrics.coverage_bp) +
           " mean_area=" + to_string(metrics.mean_area) +
           " median_area=" + to_string(metrics.median_area) +
           " p90_area=" + to_string(metrics.p90_area) +
           " outliers=" + to_string(metrics.outliers) +
           " border_sum=" + to_string(metrics.border_sum);
}
