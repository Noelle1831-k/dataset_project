#include "common.hpp"
using namespace std;
namespace engine {
string renderRow(const Territory &item) {
    return "ROW id=" + item.tid + " faction=" + item.faction + " terrain=" + terrainName(item.terrain) + " troops=" + to_string(item.troops) + " supply=" + to_string(item.supply) + " intel=" + to_string(item.intel) + " score=" + to_string(scoreOf(item)) + " status=" + statusName(statusOf(item));
}
string renderTerritory(const Territory &item) {
    return "TERRITORY id=" + item.tid + " faction=" + item.faction + " terrain=" + terrainName(item.terrain) + " troops=" + to_string(item.troops) + " supply=" + to_string(item.supply) + " intel=" + to_string(item.intel) + " score=" + to_string(scoreOf(item)) + " status=" + statusName(statusOf(item));
}
string renderRank(int position, const Territory &item) {
    return "RANK pos=" + to_string(position) + " id=" + item.tid + " faction=" + item.faction + " score=" + to_string(scoreOf(item));
}
string statsLine(const vector<Territory> &items) {
    const i64 count = static_cast<i64>(items.size());
    if (count == 0) return "STATS count=0 factions=0 total_troops=0 total_supply=0 total_intel=0 avg_score=0 median_score=0 p90_score=0 top_faction=none";
    vector<i64> scores;
    i64 troops = 0, supply = 0, intel = 0, total = 0;
    map<string, i64> factions;
    for (const Territory &item : items) {
        scores.push_back(scoreOf(item));
        troops += item.troops; supply += item.supply; intel += item.intel; total += scoreOf(item);
        factions[item.faction] += scoreOf(item);
    }
    sort(scores.begin(), scores.end());
    const i64 avg = total / count;
    const i64 median = scores[static_cast<size_t>((count - 1) / 2)];
    const i64 p90 = scores[static_cast<size_t>(((count - 1) * 9) / 10)];
    string top;
    i64 best = 0;
    for (const auto &entry : factions) {
        if (top.empty() || entry.second > best || (entry.second == best && entry.first < top)) {
            top = entry.first; best = entry.second;
        }
    }
    return "STATS count=" + to_string(count) + " factions=" + to_string(factions.size()) + " total_troops=" + to_string(troops) + " total_supply=" + to_string(supply) + " total_intel=" + to_string(intel) + " avg_score=" + to_string(avg) + " median_score=" + to_string(median) + " p90_score=" + to_string(p90) + " top_faction=" + top;
}
} // namespace engine
