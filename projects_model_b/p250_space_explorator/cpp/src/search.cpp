#include "common.hpp"

namespace engine {

static bool by_id_asc(const Body &left, const Body &right) {
    return left.id < right.id;
}

static bool by_id_desc(const Body &left, const Body &right) {
    return right.id < left.id;
}

static i64 primary_value(const Body &body, const std::string &key) {
    if (key == "orbit") {
        return body.orbit;
    }
    if (key == "mass") {
        return body.mass;
    }
    return body.hazard;
}

bool parse_filter(const std::vector<std::string> &args, FilterSpec &spec, std::string &err) {
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string &token = args[i];
        if (std::count(token.begin(), token.end(), '=') != 1) {
            err = "ERR SYNTAX";
            return false;
        }
        std::size_t mark = token.find('=');
        std::string key = token.substr(0, mark);
        std::string raw = token.substr(mark + 1);
        if (key == "kind") {
            spec.has_kind = true;
            if (!lex_kind(raw, spec.kind, err)) {
                return false;
            }
        } else if (key == "sort") {
            if (raw != "id" && raw != "orbit" && raw != "mass" && raw != "hazard") {
                err = "ERR BAD_VALUE";
                return false;
            }
            spec.sort_key = raw;
        } else if (key == "desc") {
            if (!lex_flag(raw, spec.desc, err)) {
                return false;
            }
        } else if (key == "limit") {
            if (!lex_int(raw, 0, 50, spec.limit, err)) {
                return false;
            }
        } else if (key == "min_orbit") {
            if (!lex_int(raw, 0, 100000, spec.min_orbit, err)) {
                return false;
            }
        } else if (key == "max_orbit") {
            if (!lex_int(raw, 0, 100000, spec.max_orbit, err)) {
                return false;
            }
        } else if (key == "min_hazard") {
            if (!lex_int(raw, 0, 100, spec.min_hazard, err)) {
                return false;
            }
        } else {
            err = "ERR BAD_FIELD";
            return false;
        }
    }
    if (spec.min_orbit > spec.max_orbit) {
        err = "ERR BAD_ARG";
        return false;
    }
    return true;
}

static bool matches(const Body &body, const FilterSpec &spec) {
    if (spec.has_kind && body.kind != spec.kind) {
        return false;
    }
    if (body.orbit < spec.min_orbit || body.orbit > spec.max_orbit) {
        return false;
    }
    if (body.hazard < spec.min_hazard) {
        return false;
    }
    return true;
}

std::vector<std::string> run_filter(const Registry &registry,
                                    const std::vector<std::string> &args) {
    FilterSpec spec;
    std::string err;
    if (!parse_filter(args, spec, err)) {
        return std::vector<std::string>{err};
    }
    std::vector<Body> rows;
    std::vector<Body> all = registry.values();
    for (std::size_t i = 0; i < all.size(); ++i) {
        if (matches(all[i], spec)) {
            rows.push_back(all[i]);
        }
    }
    std::size_t matched = rows.size();
    std::stable_sort(rows.begin(), rows.end(), by_id_asc);
    if (spec.sort_key == "id") {
        if (spec.desc == 1) {
            std::stable_sort(rows.begin(), rows.end(), by_id_desc);
        }
    } else if (spec.desc == 1) {
        std::stable_sort(rows.begin(), rows.end(), [&spec](const Body &left, const Body &right) {
            return primary_value(left, spec.sort_key) > primary_value(right, spec.sort_key);
        });
    } else {
        std::stable_sort(rows.begin(), rows.end(), [&spec](const Body &left, const Body &right) {
            return primary_value(left, spec.sort_key) < primary_value(right, spec.sort_key);
        });
    }
    std::size_t keep = static_cast<std::size_t>(spec.limit);
    if (rows.size() > keep) {
        rows.resize(keep);
    }
    std::vector<std::string> lines;
    lines.push_back("FILTER " + std::to_string(matched) + " " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        lines.push_back(rows[i].row());
    }
    return lines;
}

std::vector<std::string> run_leaderboard(const Registry &registry,
                                         const std::vector<std::string> &args) {
    if (args.empty() || args.size() > 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string err;
    i64 top = 0;
    if (!lex_int(args[0], 1, 25, top, err)) {
        return std::vector<std::string>{err};
    }
    bool has_kind = false;
    std::string kind;
    if (args.size() == 2) {
        if (std::count(args[1].begin(), args[1].end(), '=') != 1) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        std::size_t mark = args[1].find('=');
        if (args[1].substr(0, mark) != "kind") {
            return std::vector<std::string>{"ERR BAD_FIELD"};
        }
        if (!lex_kind(args[1].substr(mark + 1), kind, err)) {
            return std::vector<std::string>{err};
        }
        has_kind = true;
    }
    std::vector<Body> candidates;
    std::vector<Body> all = registry.values();
    for (std::size_t i = 0; i < all.size(); ++i) {
        if (!has_kind || all[i].kind == kind) {
            candidates.push_back(all[i]);
        }
    }
    std::stable_sort(candidates.begin(), candidates.end(), by_id_asc);
    std::stable_sort(candidates.begin(), candidates.end(), [](const Body &left, const Body &right) {
        return left.score() > right.score();
    });
    std::size_t keep = static_cast<std::size_t>(top);
    if (candidates.size() > keep) {
        candidates.resize(keep);
    }
    std::vector<std::string> lines;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        lines.push_back("RANK " + std::to_string(static_cast<i64>(i + 1)) + " " +
                        candidates[i].id + " " + std::to_string(candidates[i].score()));
    }
    return lines;
}

}  // namespace engine
