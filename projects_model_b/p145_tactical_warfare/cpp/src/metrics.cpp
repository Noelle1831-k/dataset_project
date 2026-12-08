#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

Stats MetricsCalculator::compute(const vector<Unit> &units) const {
    vector<int> values;
    for (const Unit &unit : units) {
        values.push_back(unit.hp);
    }
    sort(values.begin(), values.end());
    Stats stats;
    stats.total = static_cast<int>(values.size());
    for (const Unit &unit : units) {
        if (unit.active()) {
            stats.active += 1;
        }
    }
    stats.dead = stats.total - stats.active;
    int sum = 0;
    for (int value : values) {
        sum += value;
    }
    if (stats.total > 0) {
        stats.avg_hp = sum / stats.total;
        stats.median_hp = values[static_cast<size_t>((stats.total - 1) / 2)];
        int rank = (9 * stats.total + 9) / 10;
        stats.p90_hp = values[static_cast<size_t>(rank - 1)];
        if (stats.avg_hp > 0) {
            int cutoff = stats.avg_hp / 2;
            for (int value : values) {
                if (value < cutoff) {
                    stats.outliers += 1;
                }
            }
        }
    }
    return stats;
}

string MetricsCalculator::top_side(const Registry &registry) const {
    i64 blue = registry.totals[0].score;
    i64 red = registry.totals[1].score;
    if (blue > red) {
        return "blue";
    }
    if (red > blue) {
        return "red";
    }
    return "tie";
}

Status MetricsCalculator::stats_report(Registry &registry, const Parsed &parsed,
                                       vector<string> &lines) const {
    if (!parsed.only({"mode"})) {
        return Status::Syntax;
    }
    vector<Unit> units;
    for (const auto &entry : registry.units) {
        units.push_back(entry.second);
    }
    Stats stats = compute(units);
    ostringstream out;
    out << "STATS total=" << stats.total << " active=" << stats.active
        << " dead=" << stats.dead << " avg_hp=" << stats.avg_hp
        << " median_hp=" << stats.median_hp << " p90_hp=" << stats.p90_hp
        << " outliers=" << stats.outliers << " top_side=" << top_side(registry);
    lines.push_back(out.str());
    return Status::Ok;
}

Status engine::met_dispatch_report(Registry &registry, const Parsed &parsed,
                                   vector<string> &lines) {
    if (!parsed.has("mode")) {
        return Status::Syntax;
    }
    string mode = parsed.get("mode");
    if (mode == "units") {
        return srch_units_report(registry, parsed, lines);
    }
    if (mode == "leaderboard") {
        return srch_leaderboard(registry, parsed, lines);
    }
    if (mode == "stats") {
        return MetricsCalculator().stats_report(registry, parsed, lines);
    }
    return Status::BadArg;
}
