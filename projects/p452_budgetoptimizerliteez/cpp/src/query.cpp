#include "app.hpp"

bool listMatches(const Entry &entry, const std::string &cat, long long low, long long high) {
    if (cat != "ALL" && entry.cat != cat) {
        return false;
    }
    if (entry.cents < low || entry.cents > high) {
        return false;
    }
    return true;
}

std::vector<std::string> handleList(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR SYNTAX"};
    }
    const std::string &cat = tokens[1];
    if (cat != "ALL" && !validCat(cat)) {
        return {"ERR BAD_CAT"};
    }
    long long low = parseInteger(tokens[2]);
    long long high = parseInteger(tokens[3]);
    if (low < 0 || high < 0) {
        return {"ERR BAD_RANGE"};
    }
    if (low > high || high > MAX_MONEY) {
        return {"ERR BAD_RANGE"};
    }
    std::vector<const Entry *> rows;
    for (size_t i = 0; i < st.items.size(); i += 1) {
        if (listMatches(st.items[i], cat, low, high)) {
            rows.push_back(&st.items[i]);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Entry *a, const Entry *b) {
        if (a->day != b->day) {
            return a->day < b->day;
        }
        return a->eid < b->eid;
    });
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Entry *entry = rows[i];
        lines.push_back(std::to_string(entry->eid) + " " + std::string(1, entry->kind)
                        + " " + entry->cat + " " + std::to_string(entry->cents) + " "
                        + std::to_string(entry->day));
    }
    return lines;
}
