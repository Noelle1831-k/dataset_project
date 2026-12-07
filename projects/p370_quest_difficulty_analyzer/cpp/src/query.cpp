#include "app.hpp"

#include <iostream>

constexpr long long MAX_DIFFICULTY = 10000;
constexpr long long DEFAULT_LIMIT = 10000;

QueryFilters parseFilters(const std::vector<std::string> &args) {
    QueryFilters filters;
    filters.ok = false;
    filters.low = 0;
    filters.high = MAX_DIFFICULTY;
    filters.limit = DEFAULT_LIMIT;
    if (args.empty()) {
        filters.ok = true;
        filters.grade = "ANY";
        return filters;
    }
    if (args.size() != 4) {
        filters.error = "ERR BAD_ARGS";
        return filters;
    }
    if (args[0] != "ANY" && gradeIndex(args[0]) < 0) {
        filters.error = "ERR BAD_GRADE";
        return filters;
    }
    long long low = 0;
    long long high = 0;
    long long limit = 0;
    if (!parseUInt(args[1], low) || !parseUInt(args[2], high) || !parseUInt(args[3], limit)) {
        filters.error = "ERR BAD_ARGS";
        return filters;
    }
    if (!inRangeLL(low, 0, MAX_DIFFICULTY) || !inRangeLL(high, 0, MAX_DIFFICULTY)) {
        filters.error = "ERR RANGE";
        return filters;
    }
    if (low > high) {
        filters.error = "ERR RANGE";
        return filters;
    }
    if (!inRangeLL(limit, 1, MAX_LIMIT)) {
        filters.error = "ERR RANGE";
        return filters;
    }
    filters.ok = true;
    filters.grade = args[0];
    filters.low = low;
    filters.high = high;
    filters.limit = limit;
    return filters;
}

std::vector<RankEntry> collectEntries(Store &store, const QueryFilters &filters) {
    std::vector<RankEntry> entries;
    for (std::map<std::string, Quest>::iterator it = store.items.begin(); it != store.items.end(); ++it) {
        if (it->second.deleted) {
            continue;
        }
        long long difficulty = computeDifficulty(it->second);
        if (difficulty < filters.low || difficulty > filters.high) {
            continue;
        }
        if (filters.grade != "ANY" && gradeOf(difficulty) != filters.grade) {
            continue;
        }
        RankEntry entry;
        entry.difficulty = difficulty;
        entry.quest = &it->second;
        entries.push_back(entry);
    }
    return entries;
}

void cmdQuery(Store &store, const std::vector<std::string> &args) {
    QueryFilters filters = parseFilters(args);
    if (!filters.ok) {
        std::cout << filters.error << "\n";
        return;
    }
    std::vector<RankEntry> entries = collectEntries(store, filters);
    rankEntries(entries, filters.limit);
    std::cout << "QUERY " << entries.size() << "\n";
    for (const RankEntry &entry : entries) {
        std::cout << entry.quest->qid << " " << entry.difficulty << " " << gradeOf(entry.difficulty) << "\n";
    }
}
