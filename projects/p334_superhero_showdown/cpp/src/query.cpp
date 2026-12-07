#include "app.hpp"

std::string hero_report(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3 || !valid_token(tokens[2])) {
        return "ERR ARG";
    }
    Hero *hero = get_hero(store, tokens[2]);
    if (hero == nullptr) {
        return "ERR NO_HERO";
    }
    return "HERO " + hero->id + " " + hero->name + " " +
        std::to_string(hero->power) + " " + std::to_string(hero->energy) + " " +
        std::to_string(hero->wins) + " " + std::to_string(hero->losses) + " " +
        std::to_string(hero->score) + " " + std::to_string(hero->streak) + " " +
        (hero->active ? "1" : "0");
}

std::string range_report(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    ParseResult low = parse_bounded(tokens[2], 0, 9999);
    if (!low.ok()) {
        return "ERR " + low.code;
    }
    ParseResult high = parse_bounded(tokens[3], 0, 9999);
    if (!high.ok()) {
        return "ERR " + high.code;
    }
    if (low.value > high.value) {
        return "ERR RANGE";
    }
    std::vector<Hero *> matches;
    std::vector<Hero *> active = active_heroes(store);
    for (Hero *hero : active) {
        if (hero->power >= low.value && hero->power <= high.value) {
            matches.push_back(hero);
        }
    }
    std::sort(matches.begin(), matches.end(), [](Hero *left, Hero *right) {
        return left->id < right->id;
    });
    std::string output = "RANGE " + std::to_string(matches.size());
    for (Hero *hero : matches) {
        output += "\nITEM " + hero->id + " " + hero->name + " " +
            std::to_string(hero->power) + " " + std::to_string(hero->score);
    }
    return output;
}

static std::string lowercase(std::string text) {
    for (std::size_t i = 0; i < text.size(); i += 1) {
        text[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

std::string find_by_name(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3 || !valid_token(tokens[2])) {
        return "ERR ARG";
    }
    std::string needle = lowercase(tokens[2]);
    std::vector<Hero *> found;
    for (std::size_t i = 0; i < store.heroes.size(); i += 1) {
        if (lowercase(store.heroes[i].name).find(needle) != std::string::npos) {
            found.push_back(&store.heroes[i]);
        }
    }
    std::sort(found.begin(), found.end(), [](Hero *left, Hero *right) {
        return left->id < right->id;
    });
    std::string output = "FIND " + std::to_string(found.size());
    for (Hero *hero : found) {
        output += "\nITEM " + hero->id + " " + hero->name + " " +
            std::to_string(hero->power) + " " + std::to_string(hero->score);
    }
    return output;
}
