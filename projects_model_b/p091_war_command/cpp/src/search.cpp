// Predicate filtering, multi-key ordering, and bounded top-K listings.
#include "common.hpp"

namespace engine {
using namespace std;

Status srch_select(const Registry &registry, const Parsed &parsed,
                   vector<const Unit *> &units, string &error) {
    if (!lex_require_keys(parsed, {}, {"type", "status", "sector", "min_power",
                                       "sort", "order", "limit"}).empty()) {
        error = "SYNTAX";
        return Status::BadArg;
    }
    const auto &args = parsed.args;
    string kind;
    string status;
    string sector;
    if (args.count("type") != 0) {
        kind = lower_ascii(args.at("type"));
        if (!type_valid(kind)) {
            error = "UNKNOWN_TYPE";
            return Status::BadArg;
        }
    }
    if (args.count("status") != 0) {
        status = lower_ascii(args.at("status"));
        if (!posture_valid(status)) {
            error = "BAD_ARG";
            return Status::BadArg;
        }
    }
    if (args.count("sector") != 0) {
        sector = args.at("sector");
        if (!lex_valid_sector(sector)) {
            error = "BAD_ARG";
            return Status::BadArg;
        }
    }
    i64 minimum = 0;
    if (args.count("min_power") != 0 &&
        !lex_parse_int(args.at("min_power"), 0, 9999, minimum)) {
        error = "BAD_ARG";
        return Status::BadArg;
    }
    string sort_key = args.count("sort") == 0 ? "id" : lower_ascii(args.at("sort"));
    string order = args.count("order") == 0 ? "asc" : lower_ascii(args.at("order"));
    if ((sort_key != "id" && sort_key != "power" && sort_key != "upkeep") ||
        (order != "asc" && order != "desc")) {
        error = "BAD_ARG";
        return Status::BadArg;
    }
    i64 limit = 1000;
    if (args.count("limit") != 0 &&
        !lex_parse_int(args.at("limit"), 1, 1000, limit)) {
        error = "BAD_ARG";
        return Status::BadArg;
    }
    for (const Unit *unit : registry.all()) {
        if (!kind.empty() && unit->kind != kind) {
            continue;
        }
        if (!status.empty() && posture_name(unit->status) != status) {
            continue;
        }
        if (!sector.empty() && unit->sector != sector) {
            continue;
        }
        if (unit->power < minimum) {
            continue;
        }
        units.push_back(unit);
    }
    if (sort_key == "id") {
        sort(units.begin(), units.end(), [order](const Unit *left, const Unit *right) {
            return order == "asc" ? left->uid < right->uid : left->uid > right->uid;
        });
    } else {
        sort(units.begin(), units.end(), [sort_key, order](const Unit *left,
                                                          const Unit *right) {
            i64 lv = sort_key == "power" ? left->power : left->upkeep;
            i64 rv = sort_key == "power" ? right->power : right->upkeep;
            if (lv != rv) {
                return order == "asc" ? lv < rv : lv > rv;
            }
            return left->uid < right->uid;
        });
    }
    if (static_cast<i64>(units.size()) > limit) {
        units.resize(static_cast<size_t>(limit));
    }
    return units.empty() ? Status::Empty : Status::Ok;
}

vector<string> srch_render(const vector<const Unit *> &units) {
    vector<string> lines;
    for (const Unit *unit : units) {
        lines.push_back(dom_render_unit(*unit));
    }
    lines.push_back("OK FRONT count=" + to_string(units.size()));
    return lines;
}
}  // namespace engine
