#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

i64 met_mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    return total / static_cast<i64>(values.size());
}

i64 met_median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t n = values.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

Stats met_build_stats(const Registry &reg) {
    Stats stats;
    vector<i64> powers;
    vector<i64> syncs;
    for (size_t i = 0; i < reg.chars.size(); ++i) {
        if (!reg.chars[i].active) {
            continue;
        }
        powers.push_back(reg.chars[i].power);
        syncs.push_back(reg.chars[i].synergy);
    }
    stats.chars = static_cast<i64>(powers.size());
    stats.parties = static_cast<i64>(reg_count_parties(reg));
    stats.mean_power = met_mean(powers);
    stats.median_power = met_median(powers);
    stats.mean_sync = met_mean(syncs);
    Entry best;
    if (srch_top_entry(reg, best)) {
        stats.top_score = best.score;
        stats.top_pid = best.pid;
    }
    return stats;
}

string met_render_stats(const Stats &stats) {
    return "OK STATS chars=" + to_string(stats.chars) + " parties=" + to_string(stats.parties) +
           " mean_power=" + to_string(stats.mean_power) + " median_power=" + to_string(stats.median_power) +
           " mean_sync=" + to_string(stats.mean_sync) + " top_score=" + to_string(stats.top_score) +
           " top_pid=" + stats.top_pid;
}

string met_render_rank(int index, const Entry &entry) {
    return "RANK " + to_string(index) + " pid=" + entry.pid + " score=" + to_string(entry.score) +
           " roles=" + to_string(entry.roles) + " harmony=" + to_string(entry.harmony);
}
}  // namespace engine
