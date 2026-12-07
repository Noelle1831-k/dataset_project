#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string summaryText(const Stats &stats) {
    return "mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
           " p90=" + to_string(stats.p90) +
           " outliers=" + to_string(stats.outliers);
}
}  // namespace

Stats engine::evaluateMetrics(vector<i64> values) {
    sort(values.begin(), values.end());
    Stats stats;
    if (values.empty()) {
        return stats;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.mean = total / static_cast<i64>(values.size());
    const size_t count = values.size();
    if (count % 2 == 1) {
        stats.median = values[count / 2];
    } else {
        stats.median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    const size_t rank = (9 * count + 9) / 10 - 1;
    stats.p90 = values[min(rank, count - 1)];
    for (i64 value : values) {
        if (value > 2 * stats.mean) {
            ++stats.outliers;
        }
    }
    return stats;
}

vector<string> engine::buildReport(Registry &registry, const Journal &journal,
                                   const Args &args) {
    requireKeys(args, {}, {"id"});
    if (args.find("id") != args.end()) {
        const string hunterId = parseId(args.at("id"));
        const Hunter *hunter = registry.findHunter(hunterId);
        if (hunter == nullptr) {
            throw ProtocolError{Status::NoHunter};
        }
        const Stats stats = evaluateMetrics(journal.scoreGains(hunterId));
        return {"REPORT " + hunterId + " OK weapon=" + hunter->weapon +
                " armor=" + hunter->armor + " rank=" + to_string(hunter->rank) +
                " hunts=" + to_string(hunter->hunts) + " score=" +
                to_string(hunter->score) + " coins=" + to_string(hunter->coins) +
                " " + summaryText(stats)};
    }
    const Stats stats = evaluateMetrics(journal.scoreGains());
    return {"REPORT hunters=" + to_string(registry.hunterCount()) +
            " hunts_total=" + to_string(registry.totalHunts()) + " score_total=" +
            to_string(registry.totalScore()) + " " + summaryText(stats)};
}
