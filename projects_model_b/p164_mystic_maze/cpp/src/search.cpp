#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::srch_matches(const Hero& hero, const string& kind, i64 min_score) {
    if (hero.score < min_score) {
        return false;
    }
    if (kind == "active") {
        return !hero.fallen;
    }
    if (kind == "fallen") {
        return hero.fallen;
    }
    return true;
}

vector<Hero> engine::srch_order(const vector<Hero>& heroes) {
    vector<Hero> ordered = heroes;
    sort(ordered.begin(), ordered.end(), [](const Hero& left, const Hero& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.kills != right.kills) {
            return left.kills > right.kills;
        }
        return left.id < right.id;
    });
    return ordered;
}

vector<Hero> engine::srch_filter(const vector<Hero>& heroes, const string& kind, i64 min_score) {
    vector<Hero> chosen;
    for (const Hero& hero : heroes) {
        if (srch_matches(hero, kind, min_score)) {
            chosen.push_back(hero);
        }
    }
    return srch_order(chosen);
}

vector<Hero> engine::srch_top_k(const vector<Hero>& heroes, size_t limit) {
    vector<Hero> ordered = srch_order(heroes);
    if (limit < ordered.size()) {
        ordered.resize(limit);
    }
    return ordered;
}
