#include "common.hpp"

using namespace std;
using namespace engine;

static bool ident_less(const Entity &left, const Entity &right) {
    return left.ident < right.ident;
}

FilterResult engine::parse_filters(const FieldSet &fields) {
    FilterResult result;
    FilterSpec &spec = result.spec;
    if (fields.has("status")) {
        TextResult value = lex_parse_choice(
            fields.get("status"), {"active", "quarantined", "removed"});
        if (!value.ok()) {
            result.code = "BAD_STATUS";
            return result;
        }
        spec.has_status = true;
        spec.status = value.value;
    }
    if (fields.has("kind")) {
        TextResult value =
            lex_parse_choice(fields.get("kind"), {"process", "file", "log"});
        if (!value.ok()) {
            result.code = "BAD_KIND";
            return result;
        }
        spec.has_kind = true;
        spec.kind = value.value;
    }
    for (const string key : {"min_risk", "max_risk"}) {
        if (!fields.has(key)) {
            continue;
        }
        IntResult value = lex_parse_integer(fields.get(key), 0, 100);
        if (!value.ok()) {
            result.code = value.code;
            return result;
        }
        if (key == "min_risk") {
            spec.min_risk = static_cast<int>(value.value);
        } else {
            spec.max_risk = static_cast<int>(value.value);
        }
    }
    if (spec.min_risk > spec.max_risk) {
        result.code = "BAD_RANGE";
        return result;
    }
    if (fields.has("sort")) {
        TextResult value =
            lex_parse_choice(fields.get("sort"), {"risk", "id", "name"});
        if (!value.ok()) {
            result.code = "BAD_SORT";
            return result;
        }
        spec.sort = value.value;
        spec.order = value.value == "risk" ? "desc" : "asc";
    }
    if (fields.has("order")) {
        TextResult value =
            lex_parse_choice(fields.get("order"), {"asc", "desc"});
        if (!value.ok()) {
            result.code = "BAD_ORDER";
            return result;
        }
        spec.order = value.value;
    }
    if (fields.has("limit")) {
        IntResult value = lex_parse_integer(fields.get("limit"), 0, 1000);
        if (!value.ok()) {
            result.code = value.code;
            return result;
        }
        spec.has_limit = true;
        spec.limit = static_cast<int>(value.value);
    }
    return result;
}

vector<Entity> engine::select_entities(const vector<Entity> &entities,
                                       const FilterSpec &spec) {
    vector<Entity> chosen;
    for (const Entity &entity : entities) {
        if (spec.has_status && entity.status != spec.status) {
            continue;
        }
        if (spec.has_kind && entity.kind != spec.kind) {
            continue;
        }
        if (entity.risk < spec.min_risk || entity.risk > spec.max_risk) {
            continue;
        }
        chosen.push_back(entity);
    }
    bool descending = spec.order == "desc";
    if (spec.sort == "risk") {
        sort(chosen.begin(), chosen.end(), [descending](const Entity &left,
                                                        const Entity &right) {
            if (left.risk != right.risk) {
                return descending ? left.risk > right.risk
                                  : left.risk < right.risk;
            }
            return left.ident < right.ident;
        });
    } else if (spec.sort == "name") {
        sort(chosen.begin(), chosen.end(), ident_less);
        stable_sort(chosen.begin(), chosen.end(),
                    [descending](const Entity &left, const Entity &right) {
                        return descending ? left.name > right.name
                                          : left.name < right.name;
                    });
    } else {
        sort(chosen.begin(), chosen.end(), [descending](const Entity &left,
                                                        const Entity &right) {
            return descending ? left.ident > right.ident
                              : left.ident < right.ident;
        });
    }
    if (spec.has_limit && static_cast<int>(chosen.size()) > spec.limit) {
        chosen.resize(static_cast<size_t>(spec.limit));
    }
    return chosen;
}

vector<string> engine::render_rows(const vector<Entity> &entities) {
    vector<string> lines;
    for (const Entity &entity : entities) {
        ostringstream line;
        line << "ROW id=" << entity.ident << " name=" << entity.name
             << " kind=" << entity.kind << " risk=" << entity.risk
             << " status=" << entity.status;
        lines.push_back(line.str());
    }
    ostringstream total;
    total << "TOTAL n=" << entities.size();
    lines.push_back(total.str());
    return lines;
}
