#include <algorithm>

#include "app.hpp"

namespace th {

int risk_of(const Event &event) {
    int weight = category_weight(event.cat);
    return event.score * (100 + weight);
}

static bool rank_before(const Event &a, const Event &b) {
    int ra = risk_of(a);
    int rb = risk_of(b);
    if (ra != rb) {
        return ra > rb;
    }
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.host != b.host) {
        return a.host < b.host;
    }
    return a.eid < b.eid;
}

std::vector<std::string> cmd_rank(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR E_CMD");
        return lines;
    }
    int k = 0;
    if (!parse_integer(args[0], 1, K_MAX, k)) {
        lines.push_back("ERR E_RANGE");
        return lines;
    }
    const std::string &cat = args[1];
    if (cat != "ALL" && !valid_category(cat)) {
        lines.push_back("ERR E_CAT");
        return lines;
    }
    std::vector<Event> rows = scan(store, cat, SCORE_MIN, SCORE_MAX);
    if (rows.empty()) {
        lines.push_back("OK 0");
        return lines;
    }
    std::sort(rows.begin(), rows.end(), rank_before);
    int shown = k;
    if (shown > (int)rows.size()) {
        shown = (int)rows.size();
    }
    lines.push_back("OK " + std::to_string(shown));
    for (int pos = 0; pos < shown; pos += 1) {
        const Event &event = rows[(std::size_t)pos];
        lines.push_back(std::to_string(pos + 1) + " " + std::to_string(event.eid) + " " +
                        std::to_string(risk_of(event)) + " " + std::to_string(event.score) + " " +
                        event.host);
    }
    return lines;
}

}  // namespace th
