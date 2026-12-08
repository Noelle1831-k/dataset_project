#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct Query {
    bool has_origin = false, has_destination = false, has_mode = false;
    bool has_max_cost = false, has_max_time = false, has_min_distance = false;
    string origin, destination, mode;
    i64 max_cost = 0, max_time = 0, min_distance = 0, limit = 5;
    string sort = "score";
};

Status decode_query(const vector<string>& tokens, Query& query) {
    map<string, bool> seen;
    for (const string& token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0) return Status::BadArg;
        string key = token.substr(0, split);
        string raw = token.substr(split + 1);
        if (seen[key]) return Status::BadArg;
        seen[key] = true;
        i64 value = 0;
        if (key == "origin" || key == "destination") {
            if (!lex_identifier(raw)) return Status::BadArg;
            if (key == "origin") { query.has_origin = true; query.origin = raw; }
            else { query.has_destination = true; query.destination = raw; }
        } else if (key == "mode") {
            bool valid = false;
            for (const auto& mode : MODES) valid = valid || mode == raw;
            if (!valid) return Status::BadArg;
            query.has_mode = true; query.mode = raw;
        } else if (key == "max_cost") {
            if (lex_integer(raw, 0, 10000000, value) != Status::Ok) return Status::BadArg;
            query.has_max_cost = true; query.max_cost = value;
        } else if (key == "max_time") {
            if (lex_integer(raw, 1, 100000, value) != Status::Ok) return Status::BadArg;
            query.has_max_time = true; query.max_time = value;
        } else if (key == "min_distance") {
            if (lex_integer(raw, 1, 100000, value) != Status::Ok) return Status::BadArg;
            query.has_min_distance = true; query.min_distance = value;
        } else if (key == "limit") {
            if (lex_integer(raw, 1, 50, value) != Status::Ok) return Status::BadArg;
            query.limit = value;
        } else if (key == "sort") {
            if (raw != "score" && raw != "time" && raw != "cost" &&
                raw != "distance" && raw != "id") return Status::BadArg;
            query.sort = raw;
        } else {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

bool matches(const Route& route, const Query& query) {
    if (query.has_origin && route.origin != query.origin) return false;
    if (query.has_destination && route.destination != query.destination) return false;
    if (query.has_mode && route.mode != query.mode) return false;
    if (query.has_max_cost && route.cost > query.max_cost) return false;
    if (query.has_max_time && route.duration > query.max_time) return false;
    if (query.has_min_distance && route.distance < query.min_distance) return false;
    return true;
}

bool ordered_less(const Route& a, const Route& b, const string& sort) {
    if (sort == "score") {
        if (a.score() != b.score()) return a.score() > b.score();
        if (a.duration != b.duration) return a.duration < b.duration;
        if (a.cost != b.cost) return a.cost < b.cost;
        return a.id < b.id;
    }
    if (sort == "time") {
        if (a.duration != b.duration) return a.duration < b.duration;
        if (a.cost != b.cost) return a.cost < b.cost;
        return a.id < b.id;
    }
    if (sort == "cost") {
        if (a.cost != b.cost) return a.cost < b.cost;
        if (a.duration != b.duration) return a.duration < b.duration;
        return a.id < b.id;
    }
    if (sort == "distance") {
        if (a.distance != b.distance) return a.distance < b.distance;
        return a.id < b.id;
    }
    return a.id < b.id;
}
}

vector<string> engine::filter_routes(const Registry& registry, const vector<string>& args) {
    Query query;
    if (decode_query(args, query) != Status::Ok) return {"ERR BAD_ARG"};
    vector<Route> routes = registry.values();
    routes.erase(remove_if(routes.begin(), routes.end(),
        [&](const Route& route) { return !matches(route, query); }), routes.end());
    sort(routes.begin(), routes.end(), [&](const Route& a, const Route& b) {
        return ordered_less(a, b, query.sort);
    });
    vector<string> lines;
    for (size_t i = 0; i < routes.size() && static_cast<i64>(i) < query.limit; ++i) {
        lines.push_back(render_route(routes[i]));
    }
    return lines.empty() ? vector<string>{"NONE"} : lines;
}

vector<string> engine::plan_trip(const Registry& registry, const vector<string>& args) {
    if (args.size() != 4 && args.size() != 5) return {"ERR SYNTAX"};
    i64 budget = 0, max_minutes = 0, limit = 3;
    bool parsed = lex_integer(args[2], 0, 10000000, budget) == Status::Ok &&
        lex_integer(args[3], 1, 100000, max_minutes) == Status::Ok;
    if (args.size() == 5) parsed = parsed && lex_integer(args[4], 1, 10, limit) == Status::Ok;
    if (!lex_identifier(args[0]) || !lex_identifier(args[1]) || !parsed) {
        return {"ERR BAD_ARG"};
    }
    vector<Route> routes;
    for (const Route& route : registry.values()) {
        if (route.origin == args[0] && route.destination == args[1] &&
            route.cost <= budget && route.duration <= max_minutes) {
            routes.push_back(route);
        }
    }
    sort(routes.begin(), routes.end(), [](const Route& a, const Route& b) {
        return ordered_less(a, b, "score");
    });
    vector<string> lines;
    for (size_t i = 0; i < routes.size() && static_cast<i64>(i) < limit; ++i) {
        lines.push_back(render_plan(static_cast<i64>(i) + 1, routes[i]));
    }
    return lines.empty() ? vector<string>{"NONE"} : lines;
}
