#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Status shape(const map<string, string> &pairs,
             initializer_list<string> required,
             initializer_list<string> optional = {}) {
    set<string> allowed;
    for (const string &key : required) {
        if (pairs.count(key) == 0 || pairs.at(key).empty()) {
            return Status::BadArg;
        }
        allowed.insert(key);
    }
    for (const string &key : optional) {
        allowed.insert(key);
    }
    for (const auto &item : pairs) {
        if (allowed.count(item.first) == 0) {
            return Status::Field;
        }
    }
    return Status::Ok;
}

vector<string> error_line(Status status) {
    return vector<string>{err_text(status)};
}

}  // namespace

Operations::Operations(Registry &registry) : registry_(registry) {}

vector<string> Operations::add(const map<string, string> &pairs) {
    Status status = shape(pairs, {"id", "from", "to", "mode", "minutes", "km",
                                  "cost", "safety"});
    if (status != Status::Ok) {
        return error_line(status);
    }
    const string &id = pairs.at("id");
    const string &src = pairs.at("from");
    const string &dst = pairs.at("to");
    if (!valid_name(id) || !valid_name(src) || !valid_name(dst)) {
        return error_line(Status::BadArg);
    }
    string mode = upper_text(pairs.at("mode"));
    i64 minutes = 0;
    i64 km = 0;
    i64 cost = 0;
    i64 safety = 0;
    if (!parse_uint(pairs.at("minutes"), 0, minutes) ||
        !parse_uint(pairs.at("km"), 0, km) ||
        !parse_uint(pairs.at("cost"), 0, cost) ||
        !parse_uint(pairs.at("safety"), 0, safety)) {
        return error_line(Status::Bounds);
    }
    Route route = build_route(id, src, dst, mode, minutes, km, cost, safety, status);
    if (status != Status::Ok) {
        return error_line(status);
    }
    status = registry_.add(route);
    if (status != Status::Ok) {
        return error_line(status);
    }
    journal_.record_add(route);
    return vector<string>{render_route("OK ADD", route)};
}

vector<string> Operations::update(const map<string, string> &pairs) {
    Status status = shape(pairs, {"id"}, {"minutes", "km", "cost", "safety", "mode"});
    if (status != Status::Ok) {
        return error_line(status);
    }
    if (pairs.size() < 2) {
        return error_line(Status::BadArg);
    }
    const Route *found = registry_.find(pairs.at("id"));
    if (found == nullptr) {
        return error_line(Status::NotFound);
    }
    Route route = *found;
    for (const auto &item : pairs) {
        if (item.first == "id") {
            continue;
        }
        Route next;
        if (item.first == "mode") {
            next = replace_mode(route, upper_text(item.second), status);
        } else {
            i64 value = 0;
            if (!parse_uint(item.second, 0, value)) {
                return error_line(Status::Bounds);
            }
            next = replace_number(route, item.first, value, status);
        }
        if (status != Status::Ok) {
            return error_line(status);
        }
        route = next;
    }
    registry_.replace_existing(route);
    journal_.record_update(route);
    return vector<string>{render_route("OK UPDATE", route)};
}

vector<string> Operations::remove(const map<string, string> &pairs) {
    Status status = shape(pairs, {"id"});
    if (status != Status::Ok) {
        return error_line(status);
    }
    status = registry_.remove(pairs.at("id"));
    if (status != Status::Ok) {
        return error_line(status);
    }
    journal_.record_remove(pairs.at("id"));
    return vector<string>{"OK REMOVE id=" + pairs.at("id")};
}

vector<string> Operations::plan(const map<string, string> &pairs) {
    Status status = shape(pairs, {"from", "to"}, {"mode"});
    if (status != Status::Ok) {
        return error_line(status);
    }
    const string &src = pairs.at("from");
    const string &dst = pairs.at("to");
    if (!valid_name(src) || !valid_name(dst) || src == dst) {
        return error_line(Status::BadArg);
    }
    string mode;
    bool use_mode = pairs.count("mode") != 0;
    if (use_mode) {
        mode = upper_text(pairs.at("mode"));
        if (!valid_mode(mode)) {
            return error_line(Status::BadMode);
        }
    }
    PlanResult result = plan_path(registry_.routes(), src, dst, mode, use_mode);
    if (result.status != Status::Ok) {
        return error_line(result.status);
    }
    return render_plan(src, dst, result.legs);
}

vector<string> Operations::filter(const map<string, string> &pairs) {
    Status status = shape(pairs, {}, {"mode", "max_minutes", "min_safety",
                                      "sort", "limit"});
    if (status != Status::Ok) {
        return error_line(status);
    }
    FilterResult result = filter_routes(registry_.routes(), pairs);
    if (result.status != Status::Ok) {
        return error_line(result.status);
    }
    vector<string> lines;
    lines.push_back("OK FILTER matched=" + to_string(result.matched) +
                    " shown=" + to_string(result.shown.size()));
    for (const Route &route : result.shown) {
        lines.push_back(render_route("ROUTE", route));
    }
    lines.push_back(render_stats(result.shown));
    return lines;
}

vector<string> Operations::rollback(const map<string, string> &pairs) {
    Status status = shape(pairs, {"version"});
    if (status != Status::Ok) {
        return error_line(status);
    }
    i64 target = 0;
    if (!parse_uint(pairs.at("version"), 0, 1000000, target)) {
        return error_line(Status::Bounds);
    }
    status = journal_.restore(registry_, target);
    if (status != Status::Ok) {
        return error_line(status);
    }
    return vector<string>{"OK ROLLBACK version=" + to_string(target) +
                          " count=" + to_string(registry_.count())};
}
