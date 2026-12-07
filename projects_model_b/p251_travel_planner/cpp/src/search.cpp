#include "common.hpp"

namespace engine {

namespace {

bool rank_compare(const Route &a, const Route &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.cost != b.cost) {
        return a.cost < b.cost;
    }
    if (a.minutes != b.minutes) {
        return a.minutes < b.minutes;
    }
    return a.id < b.id;
}

bool cost_compare(const Route &a, const Route &b) {
    if (a.cost != b.cost) {
        return a.cost < b.cost;
    }
    if (a.minutes != b.minutes) {
        return a.minutes < b.minutes;
    }
    return a.id < b.id;
}

std::string item_line(const Route &route) {
    char buffer[192];
    std::snprintf(buffer, sizeof(buffer), "id=%s mode=%s cost=%lld time=%lld score=%lld",
                  route.id.c_str(), mode_name(route.mode),
                  static_cast<long long>(route.cost),
                  static_cast<long long>(route.minutes),
                  static_cast<long long>(route.score));
    return std::string(buffer);
}

std::size_t limit_of(const Fields &fields) {
    i64 limit = read_int(fields, "n", 1, N_MAX, false, N_DEFAULT);
    return static_cast<std::size_t>(limit);
}

}  // namespace

Lines apply_plan(Engine &engine, const Fields &fields) {
    allow_only(fields, {"from", "to", "max_cost", "max_time", "n"});
    require_keys(fields, {"from", "to"});
    std::string origin = read_code(fields, "from");
    std::string dest = read_code(fields, "to");
    i64 max_cost = read_int(fields, "max_cost", 0, COST_MAX, false, COST_MAX);
    i64 max_time = read_int(fields, "max_time", 0, TIME_MAX, false, TIME_MAX);
    std::size_t limit = limit_of(fields);
    std::vector<Route> picks;
    for (const Route &route : engine.reg.all()) {
        if (route.origin != origin || route.dest != dest) {
            continue;
        }
        if (route.cost > max_cost || route.minutes > max_time) {
            continue;
        }
        picks.push_back(route);
    }
    if (picks.empty()) {
        return Lines{"EMPTY PLAN"};
    }
    std::sort(picks.begin(), picks.end(), rank_compare);
    if (picks.size() > limit) {
        picks.resize(limit);
    }
    Lines lines{"PLAN " + std::to_string(picks.size())};
    for (std::size_t index = 0; index < picks.size(); ++index) {
        lines.push_back("PICK " + std::to_string(index + 1) + " " + item_line(picks[index]));
    }
    return lines;
}

Lines apply_filter(Engine &engine, const Fields &fields) {
    allow_only(fields, {"from", "to", "mode", "max_cost", "max_time", "min_score", "n"});
    std::string origin;
    std::string dest;
    bool has_origin = optional_code(fields, "from", origin);
    bool has_dest = optional_code(fields, "to", dest);
    Mode mode = Mode::Car;
    bool has_mode = optional_mode(fields, "mode", mode);
    i64 max_cost = read_int(fields, "max_cost", 0, COST_MAX, false, COST_MAX);
    i64 max_time = read_int(fields, "max_time", 0, TIME_MAX, false, TIME_MAX);
    i64 min_score = read_int(fields, "min_score", 0, 1000, false, 0);
    std::size_t limit = limit_of(fields);
    std::vector<Route> hits;
    for (const Route &route : engine.reg.all()) {
        if (has_origin && route.origin != origin) {
            continue;
        }
        if (has_dest && route.dest != dest) {
            continue;
        }
        if (has_mode && route.mode != mode) {
            continue;
        }
        if (route.cost > max_cost || route.minutes > max_time) {
            continue;
        }
        if (route.score < min_score) {
            continue;
        }
        hits.push_back(route);
    }
    if (hits.empty()) {
        return Lines{"EMPTY FILTER"};
    }
    std::sort(hits.begin(), hits.end(), cost_compare);
    if (hits.size() > limit) {
        hits.resize(limit);
    }
    Lines lines{"FILTER " + std::to_string(hits.size())};
    for (const Route &route : hits) {
        lines.push_back("ITEM " + item_line(route));
    }
    return lines;
}

Lines apply_leaderboard(Engine &engine, const Fields &fields) {
    allow_only(fields, {"n", "mode", "from", "to"});
    std::size_t limit = limit_of(fields);
    Mode mode = Mode::Car;
    bool has_mode = optional_mode(fields, "mode", mode);
    std::string origin;
    std::string dest;
    bool has_origin = optional_code(fields, "from", origin);
    bool has_dest = optional_code(fields, "to", dest);
    std::vector<Route> hits;
    for (const Route &route : engine.reg.all()) {
        if (has_mode && route.mode != mode) {
            continue;
        }
        if (has_origin && route.origin != origin) {
            continue;
        }
        if (has_dest && route.dest != dest) {
            continue;
        }
        hits.push_back(route);
    }
    if (hits.empty()) {
        return Lines{"EMPTY LEADERBOARD"};
    }
    std::sort(hits.begin(), hits.end(), rank_compare);
    if (hits.size() > limit) {
        hits.resize(limit);
    }
    Lines lines{"LEADERBOARD " + std::to_string(hits.size())};
    for (std::size_t index = 0; index < hits.size(); ++index) {
        const Route &route = hits[index];
        lines.push_back("RANK " + std::to_string(index + 1) + " id=" + route.id +
                        " score=" + std::to_string(route.score) +
                        " cost=" + std::to_string(route.cost) +
                        " time=" + std::to_string(route.minutes));
    }
    return lines;
}

}  // namespace engine
