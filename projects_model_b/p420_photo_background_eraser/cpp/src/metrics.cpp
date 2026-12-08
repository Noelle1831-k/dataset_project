#include "common.hpp"

using namespace std;
using namespace engine;

metrics::AreaStats metrics::area_stats(const Image &image) {
    vector<int> values;
    for (const Entry &entry : image.journal) {
        if (entry.kind == "ERASE" || entry.kind == "RESTORE") {
            values.push_back(entry.area());
        }
    }
    AreaStats stats;
    stats.count = static_cast<int>(values.size());
    if (values.empty()) {
        return stats;
    }
    sort(values.begin(), values.end());
    for (int value : values) {
        stats.total += value;
    }
    stats.mean = stats.total / stats.count;
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        stats.median = values[middle];
    } else {
        stats.median = (values[middle - 1] + values[middle]) / 2;
    }
    return stats;
}

string metrics::create_line(const Image &image) {
    return "OK CREATE id=" + image.id + " w=" + to_string(image.width) +
           " h=" + to_string(image.height) + " area=" + to_string(image.area);
}

string metrics::erase_line(const Image &image, int added) {
    return "OK ERASE id=" + image.id + " added=" + to_string(added) +
           " erased=" + to_string(erased_count(image)) +
           " coverage_bp=" + to_string(coverage_bp(image)) +
           " rev=" + to_string(image.journal.size());
}

string metrics::restore_line(const Image &image, int removed) {
    return "OK RESTORE id=" + image.id + " removed=" + to_string(removed) +
           " erased=" + to_string(erased_count(image)) +
           " coverage_bp=" + to_string(coverage_bp(image)) +
           " rev=" + to_string(image.journal.size());
}

string metrics::replace_line(const Image &image) {
    return "OK REPLACE id=" + image.id + " bg=" +
           lexer::color_text(image.bg) + " state=" + state_of(image) +
           " coverage_bp=" + to_string(coverage_bp(image)) +
           " rev=" + to_string(image.journal.size());
}

string metrics::rollback_line(const Image &image, int steps, int old_revision) {
    return "OK ROLLBACK id=" + image.id + " steps=" + to_string(steps) +
           " rev=" + to_string(old_revision) +
           " now=" + to_string(image.journal.size()) +
           " erased=" + to_string(erased_count(image)) +
           " coverage_bp=" + to_string(coverage_bp(image));
}

string metrics::inspect_line(const Image &image) {
    AreaStats stats = area_stats(image);
    int erased = erased_count(image);
    return "OK INSPECT id=" + image.id + " size=" + to_string(image.width) +
           "x" + to_string(image.height) + " bg=" + lexer::color_text(image.bg) +
           " state=" + state_of(image) + " erased=" + to_string(erased) +
           " kept=" + to_string(image.area - erased) +
           " coverage_bp=" + to_string(coverage_bp(image)) +
           " rev=" + to_string(image.journal.size()) +
           " rect_ops=" + to_string(journal::geometric_count(image)) +
           " area_mean=" + to_string(stats.mean) +
           " area_median=" + to_string(stats.median) +
           " last=" + journal::last_kind(image);
}

string metrics::leaderboard_header(size_t matched, size_t shown) {
    return "OK LEADERBOARD matched=" + to_string(matched) +
           " shown=" + to_string(shown);
}

string metrics::leaderboard_row(int rank, const Image &image) {
    return "ROW rank=" + to_string(rank) + " id=" + image.id +
           " state=" + state_of(image) +
           " coverage_bp=" + to_string(coverage_bp(image)) +
           " erased=" + to_string(erased_count(image)) +
           " rev=" + to_string(image.journal.size());
}
