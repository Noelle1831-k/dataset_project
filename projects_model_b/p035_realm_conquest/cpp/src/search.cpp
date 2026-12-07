#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::search {
static bool has(const map<string, string> &args, const string &key) {
    return args.count(key) != 0;
}

string select(const Registry &registry, const map<string, string> &args) {
    const vector<string> fields = {"army", "realm", "terrain", "status",
                                   "min_troops", "sort", "limit"};
    if (!lexer::accepts(args, fields, {})) {
        return "ERR BAD_ARGS";
    }
    bool id_ok = !has(args, "army") || lexer::parse_name(args.at("army"));
    bool realm_ok = !has(args, "realm") || lexer::parse_name(args.at("realm"));
    bool terrain_ok = !has(args, "terrain") || lexer::parse_terrain(args.at("terrain"));
    bool status_ok = !has(args, "status") || lexer::parse_status(args.at("status"));
    i64 minimum = 0;
    i64 limit = 10;
    string sort_key = "id";
    if (has(args, "min_troops") && !lexer::parse_int(args.at("min_troops"), minimum)) {
        return "ERR BAD_ARGS";
    }
    if (has(args, "limit") && !lexer::parse_int(args.at("limit"), limit)) {
        return "ERR BAD_ARGS";
    }
    if (has(args, "sort")) {
        if (!lexer::parse_sort(args.at("sort"))) {
            return "ERR BAD_ARGS";
        }
        sort_key = args.at("sort");
    }
    if (!id_ok || !realm_ok || !terrain_ok || !status_ok || limit < 1 || limit > 100) {
        return "ERR BAD_ARGS";
    }
    vector<const Army *> matches;
    for (const Army &army : registry.armies) {
        if (has(args, "army") && army.ident != args.at("army")) {
            continue;
        }
        if (has(args, "realm") && army.realm != args.at("realm")) {
            continue;
        }
        if (has(args, "terrain") && army.terrain != args.at("terrain")) {
            continue;
        }
        if (has(args, "status") && army.status != args.at("status")) {
            continue;
        }
        if (army.troops < minimum) {
            continue;
        }
        matches.push_back(&army);
    }
    sort(matches.begin(), matches.end(), [&](const Army *left, const Army *right) {
        if (left->troops != right->troops && sort_key == "troops") {
            return left->troops > right->troops;
        }
        if (sort_key == "terrain" && left->terrain != right->terrain) {
            return left->terrain < right->terrain;
        }
        if (sort_key == "realm" && left->realm != right->realm) {
            return left->realm < right->realm;
        }
        return left->ident < right->ident;
    });
    string rows;
    size_t shown = min<size_t>(matches.size(), static_cast<size_t>(limit));
    for (size_t index = 0; index < shown; ++index) {
        const Army *army = matches[index];
        if (!rows.empty()) {
            rows += ";";
        }
        rows += army->ident + ":" + army->realm + ":" + to_string(army->troops) +
                ":" + army->terrain + ":" + army->status;
    }
    if (rows.empty()) {
        rows = "-";
    }
    return "OK FILTER count=" + to_string(matches.size()) + " rows=" + rows;
}
}
