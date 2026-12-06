#include "app.hpp"

namespace {

bool rankCompare(const RankRow &left, const RankRow &right) {
    if (left.points != right.points) {
        return left.points > right.points;
    }
    return left.sid < right.sid;
}

}  // namespace

long long structureScore(const Structure &structure, long long turn) {
    long long base = structure.income * 100;
    base += totalCost(structure) * 10;
    long long age = turn - structure.buildTurn;
    return base - age;
}

std::vector<RankRow> rankStructures(const State &state, long long limit) {
    std::vector<RankRow> rows;
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        const Structure &structure = state.structures[index];
        RankRow row;
        row.points = structureScore(structure, state.turn);
        row.sid = structure.sid;
        row.kind = structure.kind;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rankCompare);
    long long available = static_cast<long long>(rows.size());
    if (limit < available) {
        rows.resize(static_cast<std::size_t>(limit));
    }
    return rows;
}

std::string renderRanking(const State &state, long long limit) {
    std::vector<RankRow> rows = rankStructures(state, limit);
    if (rows.empty()) {
        return "TOP_EMPTY";
    }
    std::string output;
    for (std::size_t index = 0; index < rows.size(); ++index) {
        if (index > 0) {
            output += "\n";
        }
        output += "TOP " + std::to_string(static_cast<long long>(index + 1)) + " " +
                  rows[index].sid + " " + rows[index].kind + " " +
                  std::to_string(rows[index].points);
    }
    return output;
}

long long topIncome(const State &state) {
    long long best = 0;
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        if (best < state.structures[index].income) {
            best = state.structures[index].income;
        }
    }
    return best;
}
