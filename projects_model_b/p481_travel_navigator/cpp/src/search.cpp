#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Label {
    i64 minutes = 0;
    i64 hops = 0;
    vector<string> path;
};

int compare_text(const string &left, const string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int compare_path(const vector<string> &left, const vector<string> &right) {
    size_t shared = min(left.size(), right.size());
    for (size_t index = 0; index < shared; ++index) {
        int order = compare_text(left[index], right[index]);
        if (order != 0) {
            return order;
        }
    }
    if (left.size() < right.size()) {
        return -1;
    }
    return left.size() > right.size() ? 1 : 0;
}

int compare_label(const Label &left, const Label &right) {
    if (left.minutes != right.minutes) {
        return left.minutes < right.minutes ? -1 : 1;
    }
    if (left.hops != right.hops) {
        return left.hops < right.hops ? -1 : 1;
    }
    return compare_path(left.path, right.path);
}

bool numeric_sort(const string &field) {
    return field == "minutes" || field == "km" || field == "cost" ||
           field == "safety";
}

i64 numeric_value(const Route &route, const string &field) {
    if (field == "minutes") {
        return route.minutes;
    }
    if (field == "km") {
        return route.km;
    }
    if (field == "cost") {
        return route.cost;
    }
    return route.safety;
}

}  // namespace

FilterResult engine::filter_routes(const map<string, Route> &routes,
                                   const map<string, string> &query) {
    FilterResult result;
    bool use_mode = false;
    string mode;
    auto mode_it = query.find("mode");
    if (mode_it != query.end()) {
        use_mode = true;
        mode = upper_text(mode_it->second);
        if (!valid_mode(mode)) {
            result.status = Status::BadMode;
            return result;
        }
    }
    bool use_max = false;
    i64 max_minutes = 0;
    auto max_it = query.find("max_minutes");
    if (max_it != query.end()) {
        use_max = true;
        if (!parse_uint(max_it->second, 0, 1440, max_minutes)) {
            result.status = Status::Bounds;
            return result;
        }
    }
    bool use_safety = false;
    i64 min_safety = 0;
    auto safety_it = query.find("min_safety");
    if (safety_it != query.end()) {
        use_safety = true;
        if (!parse_uint(safety_it->second, 0, 100, min_safety)) {
            result.status = Status::Bounds;
            return result;
        }
    }
    string sort_field = "id";
    auto sort_it = query.find("sort");
    if (sort_it != query.end()) {
        sort_field = sort_it->second;
        for (char &ch : sort_field) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
    }
    const set<string> allowed_sorts = {"id", "minutes", "km", "cost", "safety", "mode"};
    if (allowed_sorts.count(sort_field) == 0) {
        result.status = Status::Field;
        return result;
    }
    bool use_limit = false;
    i64 limit = 0;
    auto limit_it = query.find("limit");
    if (limit_it != query.end()) {
        use_limit = true;
        if (!parse_uint(limit_it->second, 1, 100, limit)) {
            result.status = Status::Bounds;
            return result;
        }
    }

    vector<Route> matches;
    for (const auto &item : routes) {
        const Route &route = item.second;
        if (use_mode && route.mode != mode) {
            continue;
        }
        if (use_max && route.minutes > max_minutes) {
            continue;
        }
        if (use_safety && route.safety < min_safety) {
            continue;
        }
        matches.push_back(route);
    }
    sort(matches.begin(), matches.end(), [&sort_field](const Route &left,
                                                       const Route &right) {
        int order = 0;
        if (numeric_sort(sort_field)) {
            i64 lvalue = numeric_value(left, sort_field);
            i64 rvalue = numeric_value(right, sort_field);
            if (lvalue != rvalue) {
                return lvalue < rvalue;
            }
        } else if (sort_field == "mode") {
            order = compare_text(left.mode, right.mode);
        }
        if (order == 0) {
            order = compare_text(left.id, right.id);
        }
        return order < 0;
    });
    result.matched = matches.size();
    if (use_limit && static_cast<size_t>(limit) < matches.size()) {
        matches.resize(static_cast<size_t>(limit));
    }
    result.shown = matches;
    return result;
}

PlanResult engine::plan_path(const map<string, Route> &routes,
                             const string &src, const string &dst,
                             const string &mode, bool use_mode) {
    PlanResult result;
    set<string> nodes;
    for (const auto &item : routes) {
        nodes.insert(item.second.src);
        nodes.insert(item.second.dst);
    }
    if (nodes.count(src) == 0 || nodes.count(dst) == 0) {
        result.status = Status::NoRoute;
        return result;
    }
    map<string, Label> best;
    Label start;
    start.minutes = 0;
    start.hops = 0;
    best[src] = start;
    vector<Route> ordered;
    for (const auto &item : routes) {
        ordered.push_back(item.second);
    }
    size_t passes = nodes.empty() ? 0 : nodes.size() - 1;
    for (size_t pass = 0; pass < passes; ++pass) {
        bool changed = false;
        for (const Route &route : ordered) {
            if (use_mode && route.mode != mode) {
                continue;
            }
            auto base_it = best.find(route.src);
            if (base_it == best.end()) {
                continue;
            }
            Label candidate;
            candidate.minutes = base_it->second.minutes + route.minutes;
            candidate.hops = base_it->second.hops + 1;
            candidate.path = base_it->second.path;
            candidate.path.push_back(route.id);
            auto current = best.find(route.dst);
            if (current == best.end() ||
                compare_label(candidate, current->second) < 0) {
                best[route.dst] = candidate;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }
    auto label = best.find(dst);
    if (label == best.end() || label->second.minutes <= 0) {
        result.status = Status::NoRoute;
        return result;
    }
    for (const string &id : label->second.path) {
        result.legs.push_back(routes.at(id));
    }
    return result;
}
