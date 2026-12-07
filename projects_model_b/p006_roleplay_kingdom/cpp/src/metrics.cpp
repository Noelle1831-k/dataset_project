#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
i64 mean(const vector<i64>& values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 median(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile(const vector<i64>& values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 index = (percent * static_cast<i64>(ordered.size()) + 99) / 100 - 1;
    i64 low = index < 0 ? 0 : index;
    i64 high = static_cast<i64>(ordered.size()) - 1;
    i64 bounded = low > high ? high : low;
    return ordered[static_cast<size_t>(bounded)];
}
} // namespace

string engine::metRollup(const Registry& registry) {
    vector<i64> powers;
    vector<i64> stability;
    for (const Kingdom& k : registry.items) {
        powers.push_back(domPower(k));
        stability.push_back(k.stability);
    }
    if (powers.empty()) {
        return "METRICS count=0 power_min=0 power_mean=0 power_median=0 power_p90=0 stability_mean=0";
    }
    i64 minimum = *min_element(powers.begin(), powers.end());
    return "METRICS count=" + to_string(powers.size()) + " power_min=" + to_string(minimum) +
           " power_mean=" + to_string(mean(powers)) +
           " power_median=" + to_string(median(powers)) +
           " power_p90=" + to_string(percentile(powers, 90)) +
           " stability_mean=" + to_string(mean(stability));
}

string engine::metState(const Registry& registry, i64 turns) {
    i64 gold = 0, food = 0, troops = 0, pop = 0;
    for (const Kingdom& k : registry.items) {
        gold += k.gold;
        food += k.food;
        troops += k.troops;
        pop += k.pop;
    }
    auto pairs = regPairCounts(registry);
    return "STATE kingdoms=" + to_string(registry.items.size()) + " turns=" + to_string(turns) +
           " gold=" + to_string(gold) + " food=" + to_string(food) +
           " troops=" + to_string(troops) + " pop=" + to_string(pop) +
           " allies=" + to_string(pairs.first) + " wars=" + to_string(pairs.second);
}
