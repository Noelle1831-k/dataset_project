#include "app.hpp"

namespace th {

bool passes(const Event &event, const std::string &cat, int lo, int hi) {
    if (cat != "ALL" && event.cat != cat) {
        return false;
    }
    if (event.score < lo) {
        return false;
    }
    if (event.score > hi) {
        return false;
    }
    return true;
}

std::string row_text(const Event &event) {
    return std::to_string(event.eid) + " " + event.host + " " + event.cat + " " +
           std::to_string(event.score) + " " + std::to_string(event.ts);
}

std::vector<Event> scan(Store &store, const std::string &cat, int lo, int hi) {
    std::vector<Event> rows;
    std::vector<int> ids = sorted_ids(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Event *event = find_event(store, ids[i]);
        if (event != nullptr && passes(*event, cat, lo, hi)) {
            rows.push_back(*event);
        }
    }
    return rows;
}

std::vector<std::string> cmd_find(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR E_CMD");
        return lines;
    }
    const std::string &cat = args[0];
    if (cat != "ALL" && !valid_category(cat)) {
        lines.push_back("ERR E_CAT");
        return lines;
    }
    int lo = 0;
    if (!parse_integer(args[1], SCORE_MIN, SCORE_MAX, lo)) {
        lines.push_back("ERR E_RANGE");
        return lines;
    }
    int hi = 0;
    if (!parse_integer(args[2], SCORE_MIN, SCORE_MAX, hi)) {
        lines.push_back("ERR E_RANGE");
        return lines;
    }
    if (lo > hi) {
        lines.push_back("ERR E_RANGE");
        return lines;
    }
    std::vector<Event> rows = scan(store, cat, lo, hi);
    lines.push_back("OK " + std::to_string((int)rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(row_text(rows[i]));
    }
    return lines;
}

}  // namespace th
