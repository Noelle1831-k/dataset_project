#include "app.hpp"

static const int POWER_MAX = 10000;

struct Filter {
    bool all_lanes;
    int lane;
    int low;
    int high;
};

static bool parse_filter(const std::vector<std::string> &argv, int lanes, Filter &out) {
    if (argv.size() != 3) {
        return false;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(argv[1], low) || !parse_int(argv[2], high)) {
        return false;
    }
    if (!in_range(low, 0, POWER_MAX) || !in_range(high, 0, POWER_MAX)) {
        return false;
    }
    if (low > high) {
        return false;
    }
    out.low = low;
    out.high = high;
    out.lane = 0;
    out.all_lanes = upper_command(argv[0]) == "ALL";
    if (!out.all_lanes) {
        if (!parse_int(argv[0], out.lane)) {
            return false;
        }
        if (!in_range(out.lane, 0, lanes - 1)) {
            return false;
        }
    }
    return true;
}

static bool matches(const Strategy &strat, const Filter &filter) {
    if (!filter.all_lanes && strat.lane != filter.lane) {
        return false;
    }
    if (strat.power < filter.low || strat.power > filter.high) {
        return false;
    }
    return true;
}

static std::string row_line(const Strategy &strat) {
    return "ROW " + std::to_string(strat.sid) + " " + strat.name + " " + std::to_string(strat.lane) +
           " " + std::to_string(strat.power) + " " + std::to_string(strat.games) + " " +
           std::to_string(strat.wins) + " " + std::to_string(strat.turns);
}

std::vector<std::string> run_query(Store &store, const std::vector<std::string> &argv) {
    std::vector<std::string> lines;
    Filter filter;
    if (!parse_filter(argv, store.lanes, filter)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<Strategy> rows = store.ordered();
    std::vector<Strategy> selected;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (matches(rows[i], filter)) {
            selected.push_back(rows[i]);
        }
    }
    std::vector<Strategy> ordered = order_rows(selected);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        lines.push_back(row_line(ordered[i]));
    }
    lines.push_back("END " + std::to_string(ordered.size()));
    return lines;
}
