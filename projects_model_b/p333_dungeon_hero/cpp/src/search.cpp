#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 rank_value(const Hero &hero, const string &field) {
    if (field == "gold") {
        return hero.gold;
    }
    if (field == "hp") {
        return hero.hp;
    }
    return hero.score;
}
}

vector<Hero> engine::srch_matching(const vector<Hero> &heroes, const string &cls,
                                   bool use_status, LifeStatus status, bool use_min,
                                   i64 min_score, bool use_max, i64 max_hp) {
    vector<Hero> selected;
    for (const Hero &hero : heroes) {
        if (!cls.empty() && hero.cls != cls) {
            continue;
        }
        if (use_status && hero.status != status) {
            continue;
        }
        if (use_min && hero.score < min_score) {
            continue;
        }
        if (use_max && hero.hp > max_hp) {
            continue;
        }
        selected.push_back(hero);
    }
    sort(selected.begin(), selected.end(), [](const Hero &left, const Hero &right) {
        return left.id < right.id;
    });
    return selected;
}

vector<Hero> engine::srch_leaderboard(const vector<Hero> &heroes, i64 top,
                                     const string &field) {
    vector<Hero> ordered = heroes;
    sort(ordered.begin(), ordered.end(), [&field](const Hero &left, const Hero &right) {
        i64 left_value = rank_value(left, field);
        i64 right_value = rank_value(right, field);
        if (left_value != right_value) {
            return left_value > right_value;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    i64 available = static_cast<i64>(ordered.size());
    size_t take = static_cast<size_t>(top < available ? top : available);
    return vector<Hero>(ordered.begin(), ordered.begin() + take);
}
