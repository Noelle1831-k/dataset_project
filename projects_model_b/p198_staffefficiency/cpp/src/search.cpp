#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::srch_parse_filter(const vector<string> &args,
                                 FilterSpec &spec, string &error) {
    if (args.size() != 4) {
        error = "ERR SYNTAX";
        return Status::BadArg;
    }
    const vector<string> allowed = {"role", "min_eff", "order", "limit"};
    map<string, string> values;
    if (!lex_parse_kv(args, allowed, values) || values.size() != 4) {
        error = "ERR SYNTAX";
        return Status::BadArg;
    }
    const string &role = values["role"];
    if (role != "*" && !dom_valid_role(role)) {
        error = "ERR ROLE";
        return Status::BadArg;
    }
    i64 minimum = 0;
    if (!lex_parse_int(values["min_eff"], 0, 10000, minimum)) {
        error = "ERR RANGE";
        return Status::BadArg;
    }
    i64 limit = 0;
    if (!lex_parse_int(values["limit"], 1, 50, limit)) {
        error = "ERR RANGE";
        return Status::BadArg;
    }
    const string &order = values["order"];
    if (order != "eff" && order != "skill" && order != "morale" && order != "id") {
        error = "ERR ARG";
        return Status::BadArg;
    }
    spec.role = role;
    spec.minimum = minimum;
    spec.order = order;
    spec.limit = static_cast<int>(limit);
    error.clear();
    return Status::Ok;
}

vector<string> engine::srch_filter(const Registry &registry,
                                   const vector<string> &args) {
    FilterSpec spec;
    string error;
    if (srch_parse_filter(args, spec, error) != Status::Ok) {
        return {error};
    }
    vector<Employee> rows;
    for (const Employee &employee : registry.all()) {
        if (spec.role != "*" && employee.role != spec.role) {
            continue;
        }
        if (dom_efficiency(employee) < spec.minimum) {
            continue;
        }
        rows.push_back(employee);
    }
    sort(rows.begin(), rows.end(), [&spec](const Employee &left, const Employee &right) {
        if (spec.order == "eff") {
            if (dom_efficiency(left) != dom_efficiency(right)) {
                return dom_efficiency(left) > dom_efficiency(right);
            }
            return left.ident < right.ident;
        }
        if (spec.order == "skill" && left.skill != right.skill) {
            return left.skill > right.skill;
        }
        if (spec.order == "morale" && left.morale != right.morale) {
            return left.morale > right.morale;
        }
        if (spec.order != "id" && dom_efficiency(left) != dom_efficiency(right)) {
            return dom_efficiency(left) > dom_efficiency(right);
        }
        return left.ident < right.ident;
    });
    size_t shown = min(rows.size(), static_cast<size_t>(spec.limit));
    vector<string> lines = {"LIST count=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Employee &item = rows[index];
        lines.push_back("ITEM rank=" + to_string(index + 1) + " id=" + item.ident +
                        " role=" + item.role + " eff=" + to_string(dom_efficiency(item)));
    }
    return lines;
}
