#include "common.hpp"

#include <numeric>

using namespace std;

namespace engine {

vector<Province> ownedRows(const State &state) {
    vector<Province> rows;
    for (const Province &row : WORLD) {
        if (isOwned(state, row.id)) {
            rows.push_back(row);
        }
    }
    return rows;
}

DefenseStats defenseStats(const vector<Province> &rows) {
    DefenseStats stats;
    stats.count = static_cast<i64>(rows.size());
    if (rows.empty()) {
        return stats;
    }
    vector<i64> values;
    for (const Province &row : rows) {
        values.push_back(row.defense);
    }
    sort(values.begin(), values.end());
    stats.total = accumulate(values.begin(), values.end(), static_cast<i64>(0));
    stats.mean = stats.total / stats.count;
    stats.median = values[static_cast<size_t>((stats.count - 1) / 2)];
    stats.p90 = values[static_cast<size_t>(((stats.count - 1) * 9) / 10)];
    for (i64 value : values) {
        if (value > 2 * stats.mean) {
            stats.outliers += 1;
        }
    }
    return stats;
}

i64 topIncomeId(const vector<Province> &rows) {
    i64 bestId = 0;
    i64 bestIncome = 0;
    for (const Province &row : rows) {
        if (bestId == 0 || row.income > bestIncome) {
            bestId = row.id;
            bestIncome = row.income;
        }
    }
    return bestId;
}

vector<string> renderReport(const State &state) {
    vector<Province> rows = ownedRows(state);
    DefenseStats stats = defenseStats(rows);
    i64 topId = topIncomeId(rows);
    i64 totalIncome = 0;
    for (const Province &row : rows) {
        totalIncome += row.income;
    }
    ostringstream head;
    head << "REPORT turn=" << state.turn << " gold=" << state.gold
         << " food=" << state.food << " wood=" << state.wood
         << " pop=" << state.pop << " land=" << state.land
         << " troops=" << troopTotal(state) << " owned=" << rows.size()
         << " score=" << scoreOf(state);
    ostringstream army;
    army << "REPORT ARMY inf=" << state.inf << " arc=" << state.arc
         << " cav=" << state.cav << " cap=" << armyCapacity(state);
    ostringstream build;
    build << "REPORT BUILD farm=" << state.farm << " market=" << state.market
          << " lumber=" << state.lumber << " barracks=" << state.barracks;
    ostringstream metric;
    metric << "REPORT METRIC count=" << stats.count << " total_income=" << totalIncome
           << " mean_def=" << stats.mean << " median_def=" << stats.median
           << " p90_def=" << stats.p90 << " outliers=" << stats.outliers
           << " top_id=" << topId;
    ostringstream ops;
    ops << "REPORT OPS wins=" << state.wins << " losses=" << state.losses
        << " marches=" << state.marches << " develops=" << state.develops
        << " steps=" << state.steps << " undos=" << state.undos;
    return {head.str(), army.str(), build.str(), metric.str(), ops.str()};
}

}  // namespace engine
