#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_integer_mean(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 engine::met_percentile(const vector<i64>& values, int percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) * static_cast<size_t>(percent) / 100;
    return ordered[index];
}

size_t engine::met_count_outliers(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    i64 ceiling = met_integer_mean(values) + 100;
    size_t total = 0;
    for (i64 value : values) {
        if (value > ceiling) {
            ++total;
        }
    }
    return total;
}

i64 engine::met_winrate_bp(i64 wins, i64 losses) {
    i64 games = wins + losses;
    return games == 0 ? 0 : wins * 10000 / games;
}

string engine::met_format_unit(const Unit& unit) {
    return dom_unit_line(unit);
}

vector<string> engine::met_render_stats(const vector<Unit>& units, const Battle& battle) {
    vector<i64> powers;
    size_t active = 0;
    for (const Unit& unit : units) {
        powers.push_back(unit.power);
        if (unit.active == 1) {
            ++active;
        }
    }
    i64 mean = met_integer_mean(powers);
    i64 median = met_median(powers);
    i64 p90 = met_percentile(powers, 90);
    i64 low = 0;
    i64 high = 0;
    if (!powers.empty()) {
        low = *min_element(powers.begin(), powers.end());
        high = *max_element(powers.begin(), powers.end());
    }
    size_t outliers = met_count_outliers(powers);
    i64 rate = met_winrate_bp(battle.wins, battle.losses);
    string summary = "STATS units=" + to_string(units.size()) +
                     " active=" + to_string(active) +
                     " wins=" + to_string(battle.wins) +
                     " losses=" + to_string(battle.losses) +
                     " winrate_bp=" + to_string(rate) +
                     " total_score=" + to_string(battle.total_score) +
                     " best_score=" + to_string(battle.best_score);
    string power = "POWER mean=" + to_string(mean) +
                   " median=" + to_string(median) +
                   " p90=" + to_string(p90) +
                   " min=" + to_string(low) +
                   " max=" + to_string(high) +
                   " outliers=" + to_string(outliers);
    return {summary, power};
}
