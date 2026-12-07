#include "app.hpp"

bool heroLess(const Hero *a, const Hero *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->hp != b->hp) {
        return a->hp > b->hp;
    }
    return a->id < b->id;
}

vector<const Hero *> orderHeroes(const GameState &state) {
    vector<const Hero *> ordered;
    for (int i = 0; i < state.heroCount; ++i) {
        ordered.push_back(&state.heroes[i]);
    }
    sort(ordered.begin(), ordered.end(), heroLess);
    return ordered;
}

vector<string> cmdRank(const GameState &state, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 1)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int limit = 0;
    if (!parseInteger(args[0], limit)) {
        out.push_back("ERR INT");
        return out;
    }
    if (limit < 1 || limit > MAX_HEROES) {
        out.push_back("ERR RANGE");
        return out;
    }
    vector<const Hero *> ordered = orderHeroes(state);
    if (ordered.empty()) {
        out.push_back("RANK_EMPTY");
        return out;
    }
    int shown = 0;
    for (size_t i = 0; i < ordered.size(); ++i) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        const Hero *hero = ordered[i];
        out.push_back("RANK " + to_string(shown) + " " + to_string(hero->id) +
                      " score=" + to_string(hero->score) + " hp=" + to_string(hero->hp) +
                      " alive=" + to_string(hero->alive));
    }
    return out;
}
