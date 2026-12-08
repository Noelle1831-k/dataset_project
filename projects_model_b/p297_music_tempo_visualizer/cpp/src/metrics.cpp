#include "common.hpp"

namespace engine {
using namespace std;

Stats met_compute(const Track& track) {
    vector<i64> ordered = track.values;
    sort(ordered.begin(), ordered.end());
    const i64 count = static_cast<i64>(ordered.size());
    i64 total = 0;
    i64 squares = 0;
    for (i64 value : ordered) {
        total += value;
        squares += value * value;
    }
    Stats stats;
    stats.n = static_cast<int>(count);
    stats.min_value = ordered.front();
    stats.max_value = ordered.back();
    stats.mean_x100 = total * 100 / count;
    if (count % 2 == 0) {
        stats.median_x2 = ordered[ordered.size() / 2 - 1] + ordered[ordered.size() / 2];
    } else {
        stats.median_x2 = ordered[ordered.size() / 2] * 2;
    }
    stats.variance_x100 = (count * squares - total * total) * 100 / (count * count);
    stats.peak = stats.max_value;
    return stats;
}

string met_format_report(const Track& track, const Stats& stats) {
    ostringstream line;
    line << "REPORT id=" << track.id << " n=" << stats.n
         << " min=" << stats.min_value << " max=" << stats.max_value
         << " mean_x100=" << stats.mean_x100 << " median_x2=" << stats.median_x2
         << " var_x100=" << stats.variance_x100 << " peak=" << stats.peak
         << " style=" << track.style;
    return line.str();
}

string met_render_spark(const Track& track, const string& mode, int width) {
    const Stats stats = met_compute(track);
    const i64 span = stats.max_value - stats.min_value;
    string palette = ".:|#@";
    if (mode == "wave") palette = ".~-+*";
    if (mode == "heat") palette = "-=+*#";
    string result;
    for (int column = 0; column < width; ++column) {
        int index = (column * track.bars) / width;
        i64 value = track.values[static_cast<size_t>(index)];
        i64 level = span == 0 ? 2 : ((value - stats.min_value) * 4) / span;
        if (level < 0) level = 0;
        if (level > 4) level = 4;
        result.push_back(palette[static_cast<size_t>(level)]);
    }
    return result;
}
}
