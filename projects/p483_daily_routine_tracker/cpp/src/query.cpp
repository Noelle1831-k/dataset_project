#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace {
bool list_order(const Routine &left, const Routine &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration;
    }
    return left.rid < right.rid;
}
}

std::vector<std::string> list_lines(Store &store) {
    std::vector<std::string> lines;
    if (store.size() == 0) {
        lines.push_back("LIST EMPTY");
        return lines;
    }
    std::vector<Routine> records = store.sortedById();
    std::sort(records.begin(), records.end(), list_order);
    for (std::size_t i = 0; i < records.size(); i += 1) {
        const Routine &item = records[i];
        std::string row = "ITEM " + item.rid + " " + item.name + " " +
            std::to_string(item.duration) + " " + std::to_string(item.priority) + " " +
            std::to_string(item.energy) + " " + std::to_string(item.ok) + " " +
            std::to_string(item.skip) + " " + std::to_string(item.streak);
        lines.push_back(row);
    }
    return lines;
}

std::string cmd_search(Store &store, const std::vector<std::string> &argv) {
    need_args(argv, 1);
    std::string needle = argv[0];
    if (needle.size() > 32) {
        throw AppError("ERR ARGS");
    }
    std::vector<std::string> hits;
    std::vector<Routine> records = store.sortedById();
    for (std::size_t i = 0; i < records.size(); i += 1) {
        if (records[i].name.find(needle) != std::string::npos) {
            hits.push_back(records[i].rid);
        }
    }
    if (hits.empty()) {
        return "SEARCH 0";
    }
    std::string line = "SEARCH " + std::to_string(hits.size());
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        line += " " + hits[i];
    }
    return line;
}
