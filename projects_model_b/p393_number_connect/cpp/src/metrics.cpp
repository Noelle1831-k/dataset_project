#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

vector<i64> sorted_lengths(const vector<Path>& paths) {
    vector<i64> vals;
    vals.reserve(paths.size());
    for (const Path& path : paths) {
        vals.push_back(path.length());
    }
    sort(vals.begin(), vals.end());
    return vals;
}

i64 mean_of(const vector<i64>& vals) {
    if (vals.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 val : vals) {
        total += val;
    }
    return total / static_cast<i64>(vals.size());
}

i64 median_of(const vector<i64>& vals) {
    i64 count = static_cast<i64>(vals.size());
    if (count == 0) {
        return 0;
    }
    i64 mid = count / 2;
    if (count % 2 == 1) {
        return vals[static_cast<size_t>(mid)];
    }
    return (vals[static_cast<size_t>(mid - 1)] + vals[static_cast<size_t>(mid)]) / 2;
}

i64 percentile_of(const vector<i64>& vals, i64 pct) {
    i64 count = static_cast<i64>(vals.size());
    if (count == 0) {
        return 0;
    }
    i64 rank = (pct * count + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > count) {
        rank = count;
    }
    return vals[static_cast<size_t>(rank - 1)];
}

Summary summarize(const vector<Path>& paths) {
    Summary summary;
    vector<i64> lengths = sorted_lengths(paths);
    summary.paths = static_cast<i64>(lengths.size());
    summary.mean = mean_of(lengths);
    summary.median = median_of(lengths);
    summary.p90 = percentile_of(lengths, 90);
    summary.best = 0;
    for (const Path& path : paths) {
        if (path.score > summary.best) {
            summary.best = path.score;
        }
    }
    return summary;
}

string render_path(const Path& path) {
    return "PATH head=" + to_string(path.head) + " len=" + to_string(path.length()) +
           " score=" + to_string(path.score);
}

vector<string> render_rows(const vector<const Path*>& rows) {
    vector<string> lines;
    lines.reserve(rows.size());
    for (const Path* path : rows) {
        lines.push_back(render_path(*path));
    }
    return lines;
}

}  // namespace engine
