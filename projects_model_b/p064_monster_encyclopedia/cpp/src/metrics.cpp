#include "common.hpp"
using namespace std;
using namespace engine;

static i64 lowerMedian(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

static i64 percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[static_cast<size_t>(((ordered.size() - 1) * percent) / 100)];
}

string engine::reportLine(const Registry &reg) {
    vector<i64> hp;
    i64 totalReward = reg.earned;
    i64 bosses = 0, maxReward = 0;
    for (const auto &monster : reg.items) {
        hp.push_back(monster.hp);
        if (monster.reward >= 50) ++bosses;
        if (monster.reward > maxReward) maxReward = monster.reward;
    }
    i64 count = reg.size();
    i64 average = count == 0 ? 0 : totalReward / count;
    i64 avgHp = count == 0 ? 0 : accumulate(hp.begin(), hp.end(), static_cast<i64>(0)) / count;
    return "REPORT monsters=" + to_string(count) + " defeated=" + to_string(reg.defeatedCount()) +
           " reward_total=" + to_string(totalReward) + " bosses=" + to_string(bosses) +
           " avg_reward=" + to_string(average) + " avg_hp=" + to_string(avgHp) +
           " median_hp=" + to_string(lowerMedian(hp)) + " p90_hp=" + to_string(percentile(hp, 90)) +
           " max_reward=" + to_string(maxReward);
}
