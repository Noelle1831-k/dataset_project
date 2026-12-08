#include "common.hpp"
using namespace std;
using namespace engine;

static i64 medianOf(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 percentileOf(const vector<i64> &values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 index = (static_cast<i64>(ordered.size()) * percent + 99) / 100 - 1;
    index = max<i64>(0, min<i64>(index, static_cast<i64>(ordered.size()) - 1));
    return ordered[static_cast<size_t>(index)];
}

Result engine::buildReport(const RunState &state, Registry &registry, Journal &journal) {
    if (!state.initialized) return failure(Status::NotInit);
    vector<i64> hps;
    for (const Enemy &enemy : registry.enemies) hps.push_back(enemy.hp);
    i64 bestBounty = 0;
    for (const Enemy &enemy : registry.enemies) {
        if (enemy.bounty > bestBounty) bestBounty = enemy.bounty;
    }
    i64 hpSum = registry.hpTotal();
    i64 meanHp = hps.empty() ? 0 : hpSum / static_cast<i64>(hps.size());
    ostringstream run;
    run << "RUN turns=" << state.turn << " kills=" << state.kills << " moves=" << state.moves
        << " upgrades=" << state.upgrades << " rollbacks=" << journal.rollbacks
        << " depth=" << journal.depth();
    ostringstream combat;
    combat << "COMBAT hp=" << state.hp << "/" << state.maxHp << " ammo=" << state.ammo
           << " score=" << state.score << " damage=" << state.damageDealt
           << " upgrades=" << state.damageLevel << "/" << state.armorLevel << "/" << state.magLevel;
    ostringstream enemies;
    enemies << "ENEMIES total=" << registry.count() << " alive=" << registry.countStatus("alive")
            << " dead=" << registry.countStatus("dead") << " hp_sum=" << hpSum
            << " hp_mean=" << meanHp << " hp_median=" << medianOf(hps)
            << " hp_p90=" << percentileOf(hps, 90);
    ostringstream score;
    score << "SCORE value=" << state.score << " best_bounty=" << bestBounty;
    return Result{Status::Ok, {"OK REPORT", run.str(), combat.str(), enemies.str(), score.str()}};
}
