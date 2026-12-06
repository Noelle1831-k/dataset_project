#include "app.hpp"

MutationResult query_detail(const Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return make_err("ARG");
    }
    int mid = 0;
    if (!parse_uint(args[0], mid)) {
        return make_err("ARG");
    }
    if (mid < 1 || mid > 9999) {
        return make_err("DOMAIN");
    }
    const Monster *mon = store_find_const(state, mid);
    if (mon == NULL) {
        return make_err("NOENT");
    }
    int flag = mon->defeated ? 1 : 0;
    std::string text = "MONSTER " + std::to_string(mon->mid) + " " + mon->name + " " +
        mon->family + " " + std::to_string(mon->tier) + " " + std::to_string(mon->hp) +
        " " + std::to_string(mon->atk) + " " + std::to_string(mon->dfn) + " " +
        std::to_string(mon->reward) + " " + mon->weakness + " " + std::to_string(flag) +
        " " + std::to_string(threat_score(*mon));
    return make_ok(text);
}

bool row_matches(const Monster &mon, const std::string &family, int low, int high) {
    if (family != "*" && mon.family != family) {
        return false;
    }
    if (mon.tier < low || mon.tier > high) {
        return false;
    }
    return true;
}

static std::vector<const Monster *> collect_rows(const Store &state,
                                                 const std::string &family,
                                                 int low, int high) {
    std::vector<const Monster *> rows;
    for (size_t index = 0; index < state.items.size(); index += 1) {
        const Monster &mon = state.items[index];
        if (row_matches(mon, family, low, high)) {
            rows.push_back(&mon);
        }
    }
    return rows;
}

MutationResult query_search(const Store &state, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return make_err("ARG");
    }
    const std::string &family = args[0];
    if (family != "*" && !is_word(family, FAMILY_MAX)) {
        return make_err("ARG");
    }
    int low = 0;
    int high = 0;
    if (!parse_uint(args[1], low) || !parse_uint(args[2], high)) {
        return make_err("ARG");
    }
    if (low < 1 || low > 10 || high < 1 || high > 10) {
        return make_err("DOMAIN");
    }
    if (low > high) {
        return make_err("DOMAIN");
    }
    const std::string &mode = args[3];
    if (!is_sort_mode(mode)) {
        return make_err("ARG");
    }
    int limit = 0;
    if (!parse_uint(args[4], limit)) {
        return make_err("ARG");
    }
    if (limit < 0 || limit > CAPACITY) {
        return make_err("DOMAIN");
    }
    std::vector<const Monster *> rows = collect_rows(state, family, low, high);
    int matched = static_cast<int>(rows.size());
    std::vector<const Monster *> ordered = rank_top(rows, mode, limit);
    std::string text = "SEARCH " + std::to_string(matched) + " " +
        std::to_string(ordered.size());
    for (size_t index = 0; index < ordered.size(); index += 1) {
        const Monster *mon = ordered[index];
        text += "\nROW " + std::to_string(mon->mid) + " " + mon->name + " " +
            mon->family + " " + std::to_string(mon->tier) + " " +
            std::to_string(mon->reward) + " " + std::to_string(threat_score(*mon));
    }
    return make_ok(text);
}
