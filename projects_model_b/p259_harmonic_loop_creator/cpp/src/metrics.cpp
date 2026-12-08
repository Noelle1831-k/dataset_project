#include "common.hpp"
using namespace std;
using namespace engine;

string engine::format_tenths(i64 value) {
    ostringstream out;
    out << value / 10 << '.' << value % 10;
    return out.str();
}

LoopStats engine::compute_stats(const Loop &loop) {
    vector<int> beats;
    for (const auto &entry : loop.chords) {
        beats.push_back(entry.second.beats);
    }
    sort(beats.begin(), beats.end());
    LoopStats stats;
    stats.count = static_cast<int>(beats.size());
    stats.total = 0;
    for (int beat : beats) {
        stats.total += beat;
    }
    stats.mean_x10 = static_cast<i64>(stats.total) * 10 / stats.count;
    size_t middle = beats.size() / 2;
    if (beats.size() % 2 == 1) {
        stats.median_x10 = static_cast<i64>(beats[middle]) * 10;
    } else {
        stats.median_x10 = static_cast<i64>(beats[middle - 1] + beats[middle]) * 5;
    }
    int rank = (9 * stats.count + 9) / 10;
    stats.p90_x10 = static_cast<i64>(beats[static_cast<size_t>(rank - 1)]) * 10;
    stats.score = loop_score(loop);
    stats.status = is_dense(loop) ? "dense" : "stable";
    stats.qualities = quality_counts(loop);
    return stats;
}

string engine::report_line(const Loop &loop) {
    LoopStats stats = compute_stats(loop);
    ostringstream out;
    out << "REPORT id=" << loop.id << " tempo=" << loop.tempo << " key=" << loop.key
        << " chords=" << stats.count << " beats=" << stats.total
        << " mean=" << format_tenths(stats.mean_x10)
        << " median=" << format_tenths(stats.median_x10)
        << " p90=" << format_tenths(stats.p90_x10)
        << " score=" << stats.score << " status=" << stats.status << " qualities=";
    for (size_t index = 0; index < qualities().size(); ++index) {
        if (index > 0) {
            out << ',';
        }
        const string &quality = qualities()[index];
        out << quality << ':' << stats.qualities[quality];
    }
    return out.str();
}
