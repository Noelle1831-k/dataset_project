#include "common.hpp"

using namespace std;

namespace engine {

i64 mean_int(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 median_int(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 percentile_floor(const vector<i64> &values, int pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t rank = static_cast<size_t>((ordered.size() - 1) * static_cast<size_t>(pct) / 100);
    return ordered[rank];
}

i64 outlier_count(const vector<i64> &values) {
    if (values.size() < 3) {
        return 0;
    }
    i64 mean = mean_int(values);
    i64 spread = 0;
    for (i64 value : values) {
        spread += value > mean ? value - mean : mean - value;
    }
    i64 mad = spread / static_cast<i64>(values.size());
    if (mad == 0) {
        return 0;
    }
    i64 count = 0;
    for (i64 value : values) {
        i64 gap = value > mean ? value - mean : mean - value;
        if (gap >= mad * 2) {
            count += 1;
        }
    }
    return count;
}

string format_kingdom(const Kingdom &kingdom) {
    return "KINGDOM " + kingdom.kid + " " + kingdom.house + " status=" + kingdom.status +
           " gold=" + to_string(kingdom.gold) + " grain=" + to_string(kingdom.grain) +
           " troops=" + to_string(kingdom.troops) + " score=" + to_string(kingdom.score()) +
           " territories=" + to_string(kingdom.holdings());
}

string format_assets(const Kingdom &kingdom) {
    return "ASSETS farm=" + to_string(kingdom.assets[0]) + " barracks=" +
           to_string(kingdom.assets[1]) + " market=" + to_string(kingdom.assets[2]) +
           " wall=" + to_string(kingdom.assets[3]);
}

string state_line(Registry &registry, Journal &journal) {
    Totals totals = registry.totals();
    return "STATE kingdoms=" + to_string(registry.size()) + " turn=" + to_string(registry.turn) +
           " journal=" + to_string(journal.size()) + " gold=" + to_string(totals.gold) +
           " troops=" + to_string(totals.troops);
}

string score_line(const vector<i64> &scores) {
    i64 high = 0;
    i64 low = 0;
    if (!scores.empty()) {
        high = *max_element(scores.begin(), scores.end());
        low = *min_element(scores.begin(), scores.end());
    }
    return "SCORE mean=" + to_string(mean_int(scores)) + " median=" + to_string(median_int(scores)) +
           " p90=" + to_string(percentile_floor(scores, 90)) + " max=" + to_string(high) +
           " min=" + to_string(low) + " outliers=" + to_string(outlier_count(scores));
}

vector<string> global_report(Registry &registry, Journal &journal, const vector<i64> &scores) {
    return {state_line(registry, journal), score_line(scores),
            "END REPORT kingdoms=" + to_string(registry.size())};
}

}  // namespace engine
