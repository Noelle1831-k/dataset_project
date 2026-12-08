#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 roster_value(const Unit& unit, const string& key) {
    if (key == "power") {
        return unit.power;
    }
    if (key == "stamina") {
        return unit.stamina;
    }
    if (key == "cost") {
        return unit.cost;
    }
    return 0;
}

string lower_text(string text) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    return text;
}

}  // namespace

RosterQuery engine::srch_parse_query(const Fields& fields) {
    lex_require_keys(fields, {"role", "active", "min_power", "max_power",
                              "sort", "order", "limit"});
    RosterQuery query;
    if (fields.has("role")) {
        query.role = lex_role(fields);
    }
    if (fields.has("active")) {
        query.active = static_cast<int>(lex_int(fields, "active", 0, 1));
    }
    if (fields.has("min_power")) {
        query.min_power = lex_int(fields, "min_power", 0, 999);
    }
    if (fields.has("max_power")) {
        query.max_power = lex_int(fields, "max_power", 0, 999);
    }
    if (query.min_power > query.max_power) {
        lex_fail(Status::Value);
    }
    if (fields.has("sort")) {
        query.sort = lower_text(fields.values.at("sort"));
        if (query.sort != "id" && query.sort != "power" &&
            query.sort != "stamina" && query.sort != "cost") {
            lex_fail(Status::Value);
        }
    }
    if (fields.has("order")) {
        query.order = lower_text(fields.values.at("order"));
        if (query.order != "asc" && query.order != "desc") {
            lex_fail(Status::Value);
        }
    }
    if (fields.has("limit")) {
        query.limit = static_cast<int>(lex_int(fields, "limit", 1, 100));
    }
    return query;
}

vector<string> engine::srch_run_roster(const vector<Unit>& units, const Fields& fields) {
    RosterQuery query = srch_parse_query(fields);
    vector<const Unit*> selected;
    for (const Unit& unit : units) {
        if (query.role.has_value() && unit.role != query.role.value()) {
            continue;
        }
        if (query.active.has_value() && unit.active != query.active.value()) {
            continue;
        }
        if (unit.power < query.min_power || unit.power > query.max_power) {
            continue;
        }
        selected.push_back(&unit);
    }
    sort(selected.begin(), selected.end(), [](const Unit* left, const Unit* right) {
        return left->id < right->id;
    });
    if (query.sort != "id") {
        const string key = query.sort;
        const bool descending = query.order == "desc";
        sort(selected.begin(), selected.end(), [key, descending](const Unit* left, const Unit* right) {
            i64 left_value = roster_value(*left, key);
            i64 right_value = roster_value(*right, key);
            if (left_value != right_value) {
                return descending ? left_value > right_value : left_value < right_value;
            }
            return left->id < right->id;
        });
    } else if (query.order == "desc") {
        sort(selected.begin(), selected.end(), [](const Unit* left, const Unit* right) {
            return left->id > right->id;
        });
    }
    size_t amount = min(selected.size(), static_cast<size_t>(query.limit));
    i64 total = 0;
    for (size_t i = 0; i < amount; ++i) {
        total += selected[i]->power;
    }
    vector<string> lines;
    lines.push_back("ROSTER count=" + to_string(amount) + " total_power=" + to_string(total));
    for (size_t i = 0; i < amount; ++i) {
        lines.push_back(met_format_unit(*selected[i]));
    }
    return lines;
}
