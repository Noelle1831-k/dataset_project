#include "app.hpp"

std::string alert_line(const Alert &alert) {
    std::string line = "ALERT " + alert.aid + " " + alert.atype + " ";
    line += std::to_string(alert.severity);
    line += " " + alert.src + " ";
    line += std::to_string(alert.score);
    line += " " + alert.status;
    return line;
}

static bool by_score_then_id(const Alert &left, const Alert &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.aid < right.aid;
}

std::vector<std::string> apply_show(Store &store,
                                    const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &aid = args[0];
    if (!valid_id(aid)) {
        out.push_back("ERR ID");
        return out;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        out.push_back("ERR MISSING");
        return out;
    }
    out.push_back(alert_line(store.items[index]));
    return out;
}

std::vector<std::string> apply_query(Store &store,
                                     const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(args[0], low) || !parse_int(args[1], high)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (low < 1 || high > 5 || low > high) {
        out.push_back("ERR RANGE");
        return out;
    }
    const std::string &wanted = args[2];
    if (wanted != "ALL" && !valid_type(wanted)) {
        out.push_back("ERR TYPE");
        return out;
    }
    std::vector<Alert> rows;
    std::vector<Alert> all = store_sorted(store);
    for (size_t i = 0; i < all.size(); i++) {
        const Alert &alert = all[i];
        if (alert.severity < low || alert.severity > high) {
            continue;
        }
        if (wanted != "ALL" && alert.atype != wanted) {
            continue;
        }
        rows.push_back(alert);
    }
    std::sort(rows.begin(), rows.end(), by_score_then_id);
    out.push_back("QUERY " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i++) {
        out.push_back(alert_line(rows[i]));
    }
    return out;
}
