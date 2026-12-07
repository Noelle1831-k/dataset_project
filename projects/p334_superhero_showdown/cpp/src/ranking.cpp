#include "app.hpp"

bool compare_heroes(const Hero *left, const Hero *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->wins != right->wins) {
        return left->wins > right->wins;
    }
    if (left->power != right->power) {
        return left->power > right->power;
    }
    return left->id < right->id;
}

std::vector<Hero *> ranked_heroes(Store &store) {
    std::vector<Hero *> heroes = active_heroes(store);
    std::sort(heroes.begin(), heroes.end(), compare_heroes);
    return heroes;
}

std::string top_report(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    ParseResult limit = parse_bounded(tokens[2], 0, 256);
    if (!limit.ok()) {
        return "ERR " + limit.code;
    }
    std::vector<Hero *> ordered = ranked_heroes(store);
    int visible = static_cast<int>(ordered.size());
    if (visible > limit.value) {
        visible = static_cast<int>(limit.value);
    }
    std::string output = "TOP " + std::to_string(visible);
    for (int i = 0; i < visible; i += 1) {
        Hero *hero = ordered[static_cast<std::size_t>(i)];
        output += "\nRANK " + std::to_string(i + 1) + " " + hero->id + " " +
            hero->name + " " + std::to_string(hero->score);
    }
    return output;
}

Hero *best_hero(Store &store) {
    std::vector<Hero *> ordered = ranked_heroes(store);
    if (ordered.empty()) {
        return nullptr;
    }
    return ordered[0];
}
