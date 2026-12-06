#include "app.hpp"

namespace {

const long long ARMY_LIMIT = 500000;

}  // namespace

long long medianIncome(const std::vector<long long> &incomes) {
    if (incomes.empty()) {
        return 0;
    }
    std::vector<long long> ordered = incomes;
    std::sort(ordered.begin(), ordered.end());
    std::size_t position = (ordered.size() - 1) / 2;
    return ordered[position];
}

std::vector<long long> collectIncomes(const State &state) {
    std::vector<long long> values;
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        values.push_back(state.structures[index].income);
    }
    return values;
}

std::string summarizeState(const State &state) {
    const std::vector<Structure> &structures = state.structures;
    long long count = static_cast<long long>(structures.size());
    long long totalIncome = 0;
    long long costSum = 0;
    long long maxIncome = 0;
    long long minIncome = 0;
    for (long long index = 0; index < count; ++index) {
        const Structure &structure = structures[static_cast<std::size_t>(index)];
        totalIncome += structure.income;
        costSum += totalCost(structure);
        if (index == 0) {
            minIncome = structure.income;
        }
        if (maxIncome < structure.income) {
            maxIncome = structure.income;
        }
        if (minIncome > structure.income) {
            minIncome = structure.income;
        }
    }
    long long mean = count > 0 ? totalIncome / count : 0;
    long long median = medianIncome(collectIncomes(state));
    long long outliers = 0;
    for (long long index = 0; index < count; ++index) {
        const Structure &structure = structures[static_cast<std::size_t>(index)];
        if (structure.income > mean * 2) {
            outliers += 1;
        }
    }
    long long upkeep = state.army / 2;
    if (upkeep > ARMY_LIMIT) {
        upkeep = ARMY_LIMIT;
    }
    return "STATS " + std::to_string(count) + " " + std::to_string(totalIncome) + " " +
           std::to_string(mean) + " " + std::to_string(median) + " " +
           std::to_string(maxIncome) + " " + std::to_string(minIncome) + " " +
           std::to_string(costSum) + " " + std::to_string(state.army) + " " +
           std::to_string(upkeep) + " " + std::to_string(state.wins) + " " +
           std::to_string(state.turn) + " " + std::to_string(outliers);
}
