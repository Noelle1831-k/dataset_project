#include "app.hpp"

std::string rank_dishes(const State &state, int k) {
    std::vector<Entry> entries = ranked_entries(state);
    std::sort(entries.begin(), entries.end(), [](const Entry &left, const Entry &right) {
        if (left.net != right.net) {
            return left.net > right.net;
        }
        return left.name < right.name;
    });
    int total = static_cast<int>(entries.size());
    int limit = k < total ? k : total;
    std::vector<std::string> lines;
    int pos = 1;
    while (pos <= limit) {
        const Entry &entry = entries[pos - 1];
        std::string line = "RANK " + std::to_string(pos) + " " + entry.name;
        line += " " + std::to_string(entry.net) + " " + std::to_string(entry.plates);
        lines.push_back(line);
        pos += 1;
    }
    if (lines.empty()) {
        return "EMPTY";
    }
    std::string joined;
    for (std::size_t i = 0; i < lines.size(); i += 1) {
        if (i > 0) {
            joined += "\n";
        }
        joined += lines[i];
    }
    return joined;
}
