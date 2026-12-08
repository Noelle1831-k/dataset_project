#include "common.hpp"

namespace engine {

using namespace std;

namespace {

bool spec_status(const string &status) {
    return status == "alive" || status == "dead" || status == "all";
}

bool spec_sort(const string &sort) {
    return sort == "id" || sort == "hp" || sort == "name" || sort == "dmg";
}

bool less_enemy(const Enemy *left, const Enemy *right, const string &sort) {
    if (sort == "hp") {
        if (left->hp != right->hp) {
            return left->hp < right->hp;
        }
        return left->id < right->id;
    }
    if (sort == "name") {
        if (left->name != right->name) {
            return left->name < right->name;
        }
        return left->id < right->id;
    }
    if (sort == "dmg") {
        if (left->damage != right->damage) {
            return left->damage > right->damage;
        }
        return left->id < right->id;
    }
    return left->id < right->id;
}

}  // namespace

bool srch_parse_filter(const Args &args, FilterSpec &spec) {
    spec = FilterSpec();
    if (args.count("min_hp") != 0) {
        if (!lex_parse_int(args.at("min_hp"), 0, kMaxHpFilter, spec.min_hp)) {
            return false;
        }
    }
    if (args.count("status") != 0) {
        spec.status = args.at("status");
        if (!spec_status(spec.status)) {
            return false;
        }
    }
    if (args.count("sort") != 0) {
        spec.sort = args.at("sort");
        if (!spec_sort(spec.sort)) {
            return false;
        }
    }
    if (args.count("limit") != 0) {
        if (!lex_parse_int(args.at("limit"), 1, kMaxLimit, spec.limit)) {
            return false;
        }
    }
    return true;
}

vector<const Enemy *> srch_select(Registry &registry, const FilterSpec &spec) {
    vector<const Enemy *> picked;
    vector<Enemy *> items = registry.all();
    for (size_t i = 0; i < items.size(); i += 1) {
        const Enemy *enemy = items[i];
        if (spec.status == "alive" && !enemy->alive) {
            continue;
        }
        if (spec.status == "dead" && enemy->alive) {
            continue;
        }
        if (enemy->hp < spec.min_hp) {
            continue;
        }
        picked.push_back(enemy);
    }
    string mode = spec.sort;
    sort(picked.begin(), picked.end(), [&mode](const Enemy *left, const Enemy *right) {
        return less_enemy(left, right, mode);
    });
    if (static_cast<i64>(picked.size()) > spec.limit) {
        picked.resize(static_cast<size_t>(spec.limit));
    }
    return picked;
}

vector<const Enemy *> srch_leaderboard(Registry &registry, size_t top) {
    vector<const Enemy *> ranked;
    vector<Enemy *> items = registry.all();
    for (size_t i = 0; i < items.size(); i += 1) {
        ranked.push_back(items[i]);
    }
    sort(ranked.begin(), ranked.end(), [](const Enemy *left, const Enemy *right) {
        if (left->damage != right->damage) {
            return left->damage > right->damage;
        }
        return left->id < right->id;
    });
    if (ranked.size() > top) {
        ranked.resize(top);
    }
    return ranked;
}

}  // namespace engine
