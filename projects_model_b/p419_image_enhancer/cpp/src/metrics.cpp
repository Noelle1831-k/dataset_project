#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::compute_stats(const Image& image) {
    vector<int> ordered(image.px.begin(), image.px.end());
    sort(ordered.begin(), ordered.end());
    const i64 n = static_cast<i64>(ordered.size());
    i64 sum = 0;
    for (int value : ordered) {
        sum += value;
    }
    i64 p90_index = (90 * n + 99) / 100 - 1;
    p90_index = max<i64>(0, min<i64>(n - 1, p90_index));
    Stats stats;
    stats.n = n;
    stats.min_value = ordered.front();
    stats.max_value = ordered.back();
    stats.mean = sum / n;
    stats.median = ordered[static_cast<size_t>((n - 1) / 2)];
    stats.p90 = ordered[static_cast<size_t>(p90_index)];
    stats.checksum = pixel_checksum(image);
    return stats;
}

vector<int> engine::histogram(const Image& image) {
    vector<int> counts(8, 0);
    for (unsigned char byte : image.px) {
        const int value = static_cast<int>(byte);
        counts[static_cast<size_t>(min(7, value / 32))] += 1;
    }
    return counts;
}

i64 engine::metric_value(const Image& image, const string& name) {
    vector<int> ordered(image.px.begin(), image.px.end());
    sort(ordered.begin(), ordered.end());
    if (name == "min") {
        return ordered.front();
    }
    if (name == "max") {
        return ordered.back();
    }
    if (name == "mean") {
        i64 sum = 0;
        for (int value : ordered) {
            sum += value;
        }
        return sum / static_cast<i64>(ordered.size());
    }
    if (name == "checksum") {
        return pixel_checksum(image);
    }
    return -1;
}

string engine::format_inspect(const Image& image) {
    const Stats stats = compute_stats(image);
    const vector<int> bins = histogram(image);
    ostringstream output;
    output << "OK INSPECT " << image.id << ' ' << image.w << ' ' << image.h << ' '
           << stats.n << ' ' << stats.min_value << ' ' << stats.max_value << ' '
           << stats.mean << ' ' << stats.median << ' ' << stats.p90 << ' '
           << stats.checksum << ' ';
    for (size_t index = 0; index < bins.size(); ++index) {
        if (index > 0) {
            output << ',';
        }
        output << bins[index];
    }
    return output.str();
}
