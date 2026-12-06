#include "app.hpp"

std::vector<Structure> selectStructures(State &state, const std::string &kind,
                                        long long minIncome) {
    std::vector<Structure> selected;
    std::vector<std::string> ids = orderedIds(state);
    for (std::size_t index = 0; index < ids.size(); ++index) {
        Structure *structure = findStructure(state, ids[index]);
        if (structure == NULL) {
            continue;
        }
        if (kind != "ALL" && structure->kind != kind) {
            continue;
        }
        if (structure->income < minIncome) {
            continue;
        }
        selected.push_back(*structure);
    }
    return selected;
}

long long incomeTotal(const State &state, const std::string &kind) {
    long long total = 0;
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        const Structure &structure = state.structures[index];
        if (kind != "ALL" && structure.kind != kind) {
            continue;
        }
        total += structure.income;
    }
    return total;
}

std::string buildRow(const Structure &structure, long long turn) {
    return "ROW " + structure.sid + " " + structure.kind + " " +
           std::to_string(structure.income) + " " +
           std::to_string(structureScore(structure, turn));
}

Filter parseFilter(const std::vector<std::string> &args) {
    Filter filter;
    filter.kind = "ALL";
    filter.floor = 0;
    if (args.size() != 2) {
        filter.code = "ERR ARGS";
        return filter;
    }
    if (args[0] != "ALL" && !validKind(args[0])) {
        filter.code = "ERR RANGE";
        return filter;
    }
    long long floor = 0;
    std::string code = parseIntCode(args[1], 0, 1000000, floor);
    if (!code.empty()) {
        filter.code = code;
        return filter;
    }
    filter.kind = args[0];
    filter.floor = floor;
    filter.code = "";
    return filter;
}
