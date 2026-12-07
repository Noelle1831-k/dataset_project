#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::meanOf(const vector<i64>& values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 engine::medianOf(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[mid];
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 engine::dominanceBp(i64 owned, i64 total) {
    if (total <= 0) return 0;
    return owned * 10000 / total;
}

string engine::renderTerritory(const Territory& territory) {
    return "OK INSPECT id=" + territory.tid + " name=" + territory.name
        + " terrain=" + territory.terrain + " owner=" + territory.owner
        + " troops=" + to_string(territory.troops) + " fort="
        + to_string(territory.fort) + " resource=" + to_string(territory.resource)
        + " power=" + to_string(territory.power());
}

string engine::renderReport(const GameState& state) {
    vector<Territory> owned = state.registry.owned();
    vector<i64> troops;
    for (const Territory& territory : owned) troops.push_back(territory.troops);
    vector<Territory> ordered = owned;
    sort(ordered.begin(), ordered.end(), [](const Territory& left, const Territory& right) {
        if (left.power() != right.power()) return left.power() > right.power();
        return left.tid < right.tid;
    });
    string top = "-";
    if (!ordered.empty()) top = ordered[0].tid + ":" + to_string(ordered[0].power());
    i64 ownedCount = static_cast<i64>(owned.size());
    i64 total = static_cast<i64>(state.registry.count());
    return "OK REPORT faction=" + state.faction + " owned=" + to_string(ownedCount)
        + " total=" + to_string(total) + " dominance_bp="
        + to_string(dominanceBp(ownedCount, total)) + " gold="
        + to_string(state.gold) + " turn=" + to_string(state.turn) + " troops="
        + to_string(state.registry.totalTroops()) + " income="
        + to_string(state.registry.income()) + " mean_troops="
        + to_string(meanOf(troops)) + " median_troops=" + to_string(medianOf(troops))
        + " top=" + top;
}

string engine::renderFilter(const vector<Territory>& items) {
    if (items.empty()) return "OK FILTER count=0 ids=-";
    string body;
    for (size_t index = 0; index < items.size(); ++index) {
        if (index > 0) body += ",";
        body += items[index].tid;
    }
    return "OK FILTER count=" + to_string(static_cast<i64>(items.size())) + " ids=" + body;
}

string engine::renderBoard(i64 k, const vector<Territory>& items) {
    if (items.empty()) return "OK LEADERBOARD k=" + to_string(k) + " entries=-";
    string body;
    for (size_t index = 0; index < items.size(); ++index) {
        if (index > 0) body += ",";
        body += items[index].tid + ":" + to_string(items[index].power());
    }
    return "OK LEADERBOARD k=" + to_string(k) + " entries=" + body;
}
