#include "common.hpp"

using namespace std;
using namespace engine;

Metrics engine::compute_metrics(const Registry &reg) {
    Metrics metrics;
    vector<int> vals;
    i64 total = 0;
    for (const auto &entry : reg.arrows) {
        const Arrow &arrow = entry.second;
        int dist = manhattan(arrow.x, arrow.y, reg.gx, reg.gy);
        vals.push_back(dist);
        total += dist;
        metrics.hist[arrow.dir] += 1;
    }
    sort(vals.begin(), vals.end());
    int count = static_cast<int>(vals.size());
    metrics.count = count;
    if (count == 0) {
        return metrics;
    }
    metrics.mean = (total * 100) / count;
    if (count % 2 == 1) {
        metrics.median = vals[count / 2];
    } else {
        metrics.median = (vals[count / 2 - 1] + vals[count / 2]) / 2;
    }
    int idx = min(count - 1, (9 * count) / 10);
    metrics.p90 = vals[static_cast<size_t>(idx)];
    for (int value : vals) {
        if (value > 2 * metrics.median) {
            metrics.outliers += 1;
        }
    }
    return metrics;
}

string engine::stats_line(const Registry &reg) {
    Metrics m = compute_metrics(reg);
    char buf[320];
    std::snprintf(buf, sizeof(buf),
                  "STATS arrows=%d mean_x100=%lld median=%d p90=%d outliers=%d up=%d right=%d down=%d left=%d",
                  m.count, static_cast<long long>(m.mean), m.median, m.p90, m.outliers,
                  m.hist[0], m.hist[1], m.hist[2], m.hist[3]);
    return string(buf);
}

string engine::grade_for(i64 score) {
    if (score >= 9500) {
        return "A";
    }
    if (score >= 8500) {
        return "B";
    }
    if (score >= 7000) {
        return "C";
    }
    if (score >= 5000) {
        return "D";
    }
    return "E";
}

string engine::eval_line(const Registry &reg) {
    int arrows = reg.arrow_count();
    int dist = manhattan(reg.px, reg.py, reg.gx, reg.gy);
    i64 score = 10000 - 300 * static_cast<i64>(arrows) - 50 * reg.ticks - 25 * static_cast<i64>(dist);
    if (score < 0) {
        score = 0;
    }
    i64 optimal = manhattan(reg.sx, reg.sy, reg.gx, reg.gy);
    i64 efficiency = 0;
    if (reg.ticks > 0) {
        efficiency = (optimal * 10000) / reg.ticks;
        if (efficiency > 10000) {
            efficiency = 10000;
        }
    }
    char buf[256];
    std::snprintf(buf, sizeof(buf),
                  "EVAL arrows=%d ticks=%lld dist=%d score=%lld grade=%s optimal=%lld efficiency=%lld",
                  arrows, static_cast<long long>(reg.ticks), dist, static_cast<long long>(score),
                  grade_for(score).c_str(), static_cast<long long>(optimal),
                  static_cast<long long>(efficiency));
    return string(buf);
}

string engine::state_line(const Registry &reg) {
    if (!reg.active) {
        return "STATE active=0";
    }
    char buf[320];
    std::snprintf(buf, sizeof(buf),
                  "STATE size=%d pos=%d,%d start=%d,%d goal=%d,%d arrows=%d walls=%d ticks=%lld steps=%d status=%s",
                  reg.size, reg.px, reg.py, reg.sx, reg.sy, reg.gx, reg.gy, reg.arrow_count(),
                  reg.wall_count(), static_cast<long long>(reg.ticks), reg.steps,
                  run_name(reg.phase).c_str());
    return string(buf);
}
