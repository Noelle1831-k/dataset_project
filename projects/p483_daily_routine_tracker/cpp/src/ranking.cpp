#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace {
bool rank_order(const Routine &left, const Routine &right) {
    if (left.score() != right.score()) {
        return left.score() > right.score();
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration;
    }
    return left.rid < right.rid;
}
}

std::vector<Routine> ranked(Store &store) {
    std::vector<Routine> records = store.sortedById();
    std::sort(records.begin(), records.end(), rank_order);
    return records;
}

std::string cmd_top(Store &store, const std::vector<std::string> &argv) {
    need_args(argv, 1);
    int limit = parse_int(argv[0], 1, 100);
    std::vector<Routine> records = ranked(store);
    if (records.empty()) {
        return "TOP 0";
    }
    std::size_t take = static_cast<std::size_t>(limit);
    if (take > records.size()) {
        take = records.size();
    }
    std::string line = "TOP " + std::to_string(take);
    for (std::size_t i = 0; i < take; i += 1) {
        line += " " + records[i].rid + " " + std::to_string(records[i].score());
    }
    return line;
}

std::string cmd_plan(Store &store, const std::vector<std::string> &argv) {
    need_args(argv, 1);
    int budget = parse_int(argv[0], 0, 1440);
    std::vector<Routine> records = store.sortedById();
    int count = static_cast<int>(records.size());
    if (count == 0 || budget == 0) {
        return "PLAN 0 0 0 -";
    }
    int width = budget + 1;
    std::vector<std::vector<int> > table;
    table.assign(static_cast<std::size_t>(count + 1), std::vector<int>(width, 0));
    for (int i = 1; i <= count; i += 1) {
        const Routine &item = records[static_cast<std::size_t>(i - 1)];
        int value = item.priority * 100 + item.energy;
        int span = item.duration;
        std::vector<int> &row = table[static_cast<std::size_t>(i)];
        const std::vector<int> &prev = table[static_cast<std::size_t>(i - 1)];
        for (int room = 0; room < width; room += 1) {
            int best = prev[static_cast<std::size_t>(room)];
            if (room >= span) {
                int taken = prev[static_cast<std::size_t>(room - span)] + value;
                if (taken > best) {
                    best = taken;
                }
            }
            row[static_cast<std::size_t>(room)] = best;
        }
    }
    std::vector<std::string> chosen;
    int room = budget;
    for (int i = count; i > 0; i -= 1) {
        if (table[static_cast<std::size_t>(i)][static_cast<std::size_t>(room)] ==
            table[static_cast<std::size_t>(i - 1)][static_cast<std::size_t>(room)]) {
            continue;
        }
        const Routine &item = records[static_cast<std::size_t>(i - 1)];
        chosen.push_back(item.rid);
        room -= item.duration;
    }
    std::sort(chosen.begin(), chosen.end());
    if (chosen.empty()) {
        return "PLAN 0 0 0 -";
    }
    int used = budget - room;
    int total = table[static_cast<std::size_t>(count)][static_cast<std::size_t>(budget)];
    std::string line = "PLAN " + std::to_string(total) + " " + std::to_string(used) +
        " " + std::to_string(chosen.size()) + " ";
    for (std::size_t i = 0; i < chosen.size(); i += 1) {
        if (i > 0) {
            line += ",";
        }
        line += chosen[i];
    }
    return line;
}
