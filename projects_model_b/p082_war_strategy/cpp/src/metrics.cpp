#include "common.hpp"

using namespace std;

namespace engine {

struct Stats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 minimum = 0;
    i64 maximum = 0;
};

static Stats statistics(const vector<Territory> &items) {
    Stats stats;
    vector<i64> incomes;
    for (const Territory &item : items) {
        incomes.push_back(item.income);
    }
    sort(incomes.begin(), incomes.end());
    stats.count = static_cast<i64>(incomes.size());
    if (incomes.empty()) {
        return stats;
    }
    for (i64 income : incomes) {
        stats.total += income;
    }
    stats.mean = stats.total / stats.count;
    const size_t middle = incomes.size() / 2;
    if (incomes.size() % 2 == 1) {
        stats.median = incomes[middle];
    } else {
        stats.median = (incomes[middle - 1] + incomes[middle]) / 2;
    }
    const i64 rank = (90 * stats.count + 99) / 100 - 1;
    const i64 safeRank = max<i64>(0, min<i64>(stats.count - 1, rank));
    stats.p90 = incomes[static_cast<size_t>(safeRank)];
    stats.minimum = incomes.front();
    stats.maximum = incomes.back();
    return stats;
}

string territoryFields(const Territory &territory) {
    ostringstream line;
    line << "id=" << territory.id << " owner=" << territory.owner
         << " terrain=" << territory.terrain << " income=" << territory.income
         << " troops=" << territory.troops << " defense=" << territory.defense
         << " fort=" << territory.fort << " develop=" << territory.develop
         << " gold=" << territory.gold;
    return line.str();
}

string renderInspect(const Territory &territory) {
    return "TERRITORY " + territoryFields(territory);
}

vector<string> renderFilter(const vector<Territory> &rows) {
    vector<string> lines;
    lines.push_back("OK REPORT mode=filter count=" + to_string(rows.size()));
    for (const Territory &territory : rows) {
        lines.push_back("T " + territoryFields(territory));
    }
    return lines;
}

vector<string> renderLeaderboard(const vector<OwnerScore> &rows) {
    vector<string> lines;
    lines.push_back("OK REPORT mode=leaderboard count=" + to_string(rows.size()));
    for (const OwnerScore &row : rows) {
        ostringstream line;
        line << "R owner=" << row.owner << " territories=" << row.territories
             << " troops=" << row.troops << " income=" << row.income
             << " gold=" << row.gold << " score=" << row.score;
        lines.push_back(line.str());
    }
    return lines;
}

string renderStats(const vector<Territory> &items, size_t ownerCount) {
    const Stats stats = statistics(items);
    i64 troops = 0;
    i64 gold = 0;
    for (const Territory &item : items) {
        troops += item.troops;
        gold += item.gold;
    }
    ostringstream line;
    line << "OK REPORT mode=stats territories=" << stats.count
         << " owners=" << ownerCount << " total_troops=" << troops
         << " total_income=" << stats.total << " total_gold=" << gold
         << " mean_income=" << stats.mean << " median_income=" << stats.median
         << " p90_income=" << stats.p90 << " min_income=" << stats.minimum
         << " max_income=" << stats.maximum;
    return line.str();
}

}  // namespace engine
