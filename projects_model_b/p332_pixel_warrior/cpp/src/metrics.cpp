#include "common.hpp"

namespace engine {

using namespace std;

i64 met_mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / static_cast<i64>(values.size());
}

i64 met_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t count = ordered.size();
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

i64 met_p90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 count = static_cast<i64>(ordered.size());
    i64 index = (9 * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

vector<string> met_report(const RunState &state, Registry &registry,
                          const vector<const Enemy *> &ranked) {
    vector<i64> hp_values;
    vector<Enemy *> living = registry.alive();
    for (size_t i = 0; i < living.size(); i += 1) {
        hp_values.push_back(living[i]->hp);
    }
    vector<string> lines;
    lines.push_back("REPORT score=" + to_string(state.score) + " kills=" + to_string(state.kills) +
                    " turn=" + to_string(state.turn) + " alive=" + to_string(registry.alive_count()) +
                    " total=" + to_string(registry.size()) + " weapon=" + state.weapon +
                    " level=" + to_string(state.level));
    lines.push_back("STATS hp_mean=" + to_string(met_mean(hp_values)) +
                    " hp_median=" + to_string(met_median(hp_values)) +
                    " hp_p90=" + to_string(met_p90(hp_values)));
    for (size_t i = 0; i < ranked.size(); i += 1) {
        lines.push_back("TOP rank=" + to_string(static_cast<i64>(i + 1)) +
                        " id=" + to_string(ranked[i]->id) +
                        " dmg=" + to_string(ranked[i]->damage));
    }
    return lines;
}

}  // namespace engine
