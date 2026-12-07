#include "app.hpp"

bool rankLess(const Entry *a, const Entry *b) {
    if (a->cents != b->cents) {
        return a->cents > b->cents;
    }
    return a->eid < b->eid;
}

std::vector<std::string> handleRank(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR SYNTAX"};
    }
    long long count = parseInteger(tokens[1]);
    if (count < 0) {
        return {"ERR SYNTAX"};
    }
    if (count < 1 || count > 100) {
        return {"ERR BAD_N"};
    }
    std::vector<const Entry *> picks;
    for (size_t i = 0; i < st.items.size(); i += 1) {
        if (st.items[i].kind == 'E') {
            picks.push_back(&st.items[i]);
        }
    }
    std::sort(picks.begin(), picks.end(), rankLess);
    int limit = static_cast<int>(count);
    if (limit > static_cast<int>(picks.size())) {
        limit = static_cast<int>(picks.size());
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(limit));
    int pos = 0;
    while (pos < limit) {
        const Entry *entry = picks[static_cast<size_t>(pos)];
        lines.push_back(std::to_string(pos + 1) + " " + std::to_string(entry->eid) + " "
                        + entry->cat + " " + std::to_string(entry->cents));
        pos += 1;
    }
    return lines;
}
