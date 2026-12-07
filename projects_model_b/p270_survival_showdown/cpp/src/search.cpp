#include "common.hpp"

using namespace std;

namespace engine {

struct FilterOptions {
    string key;
    string value;
    string sort_key;
    string order;
    int limit = 20;
};

static bool parse_filter(const map<string, string> &tokens, FilterOptions &options,
                         string &error) {
    string err = lex_keys(tokens, {"mode", "key", "value"},
                          {"sort", "order", "limit"});
    if (!err.empty()) {
        error = err;
        return false;
    }
    options.key = tokens.at("key");
    if (options.key != "kind" && options.key != "state" &&
        options.key != "sector") {
        error = "BAD_ARG";
        return false;
    }
    options.value = tokens.at("value");
    if (options.key == "kind") {
        if (!lex_choice(options.value, dom_kinds())) {
            error = "BAD_ARG";
            return false;
        }
    } else if (options.key == "state") {
        if (!lex_choice(options.value, {"active", "down"})) {
            error = "BAD_ARG";
            return false;
        }
    } else {
        i64 sector = 0;
        if (!lex_int(options.value, 0, MAX_SECTOR, sector)) {
            error = "BAD_ARG";
            return false;
        }
    }
    auto sort_it = tokens.find("sort");
    options.sort_key = sort_it == tokens.end() ? "id" : sort_it->second;
    if (options.sort_key != "id" && options.sort_key != "hp" &&
        options.sort_key != "threat" && options.sort_key != "sector") {
        error = "BAD_ARG";
        return false;
    }
    auto order_it = tokens.find("order");
    options.order = order_it == tokens.end() ? "asc" : order_it->second;
    if (options.order != "asc" && options.order != "desc") {
        error = "BAD_ARG";
        return false;
    }
    auto limit_it = tokens.find("limit");
    string limit_text = limit_it == tokens.end() ? "20" : limit_it->second;
    i64 limit = 0;
    if (!lex_int(limit_text, 1, 50, limit)) {
        error = "BAD_ARG";
        return false;
    }
    options.limit = static_cast<int>(limit);
    return true;
}

static bool matches(const Enemy &enemy, const string &key, const string &value) {
    if (key == "kind") {
        return enemy.kind == value;
    }
    if (key == "state") {
        return enemy.state_word() == value;
    }
    i64 sector = 0;
    lex_int(value, 0, MAX_SECTOR, sector);
    return enemy.sector == static_cast<int>(sector);
}

static bool primary_less(const Enemy &left, const Enemy &right,
                         const string &sort_key, bool descending) {
    if (sort_key == "hp") {
        return descending ? left.hp > right.hp : left.hp < right.hp;
    }
    if (sort_key == "threat") {
        return descending ? left.threat > right.threat : left.threat < right.threat;
    }
    if (sort_key == "sector") {
        return descending ? left.sector > right.sector : left.sector < right.sector;
    }
    return descending ? left.ident > right.ident : left.ident < right.ident;
}

bool search_filter(const Registry &registry,
                   const map<string, string> &tokens,
                   vector<string> &lines, string &error) {
    FilterOptions options;
    if (!parse_filter(tokens, options, error)) {
        return false;
    }
    vector<Enemy> matches_list;
    for (const Enemy &enemy : registry.all()) {
        if (matches(enemy, options.key, options.value)) {
            matches_list.push_back(enemy);
        }
    }
    stable_sort(matches_list.begin(), matches_list.end(),
                [](const Enemy &left, const Enemy &right) {
                    return left.ident < right.ident;
                });
    bool descending = options.order == "desc";
    stable_sort(matches_list.begin(), matches_list.end(),
                [&options, descending](const Enemy &left, const Enemy &right) {
                    return primary_less(left, right, options.sort_key, descending);
                });
    int returned = static_cast<int>(matches_list.size());
    if (returned > options.limit) {
        returned = options.limit;
    }
    lines.clear();
    lines.push_back(met_filter_header(static_cast<int>(matches_list.size()),
                                      returned, registry.total()));
    for (int index = 0; index < returned; ++index) {
        lines.push_back(met_enemy(matches_list[static_cast<size_t>(index)]));
    }
    return true;
}

}  // namespace engine
