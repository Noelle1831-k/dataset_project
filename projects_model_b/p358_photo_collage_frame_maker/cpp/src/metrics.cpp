#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median_of(vector<i64> values) {
    if (values.empty()) return 0;
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 percentile90_of(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 rank = max<i64>(0, static_cast<i64>((90 * values.size() + 99) / 100) - 1);
    return values[static_cast<size_t>(rank)];
}

vector<string> engine::build_report(Registry &registry) {
    vector<Photo> photos = registry.ordered();
    vector<Photo> placed;
    for (const Photo &photo : photos) if (photo.placed) placed.push_back(photo);
    i64 total_area = 0;
    for (const Photo &photo : placed) total_area += visible_area(photo);
    i64 coverage = total_area * 10000 / (CANVAS * CANVAS);
    vector<i64> scales;
    for (const Photo &photo : placed) scales.push_back(photo.scale_bp);
    sort(scales.begin(), scales.end());
    i64 mean_scale = 0;
    if (!scales.empty()) {
        i64 total = 0;
        for (i64 scale : scales) total += scale;
        mean_scale = total / static_cast<i64>(scales.size());
    }
    set<i64> layer_set;
    for (const Photo &photo : placed) layer_set.insert(photo.layer);
    i64 outliers = 0;
    for (i64 scale : scales) if (scale < 5000 || scale > 15000) ++outliers;
    const Photo *top = nullptr;
    for (const Photo &photo : placed) {
        if (top == nullptr || visible_area(photo) > visible_area(*top)
            || (visible_area(photo) == visible_area(*top) && photo.id < top->id)) top = &photo;
    }
    vector<string> lines;
    lines.push_back("REPORT items=" + to_string(photos.size()) + " placed=" + to_string(placed.size())
        + " layers=" + to_string(layer_set.size()) + " coverage_bp=" + to_string(coverage)
        + " mean_scale=" + to_string(mean_scale) + " median_scale=" + to_string(median_of(scales))
        + " p90_scale=" + to_string(percentile90_of(scales)) + " outliers=" + to_string(outliers));
    if (top == nullptr) lines.push_back("TOP none");
    else lines.push_back("TOP id=" + top->id + " area=" + to_string(visible_area(*top)));
    string histogram = "FRAMES";
    for (Frame frame : {Frame::None, Frame::Oak, Frame::Gold, Frame::Film, Frame::Linen}) {
        i64 count = 0;
        for (const Photo &photo : photos) if (photo.frame == frame) ++count;
        histogram += " " + string(frame_name(frame)) + "=" + to_string(count);
    }
    lines.push_back(histogram);
    return lines;
}
