#include "app.hpp"

#include <iostream>

namespace app {

std::vector<std::string> handle_find(Store &store,
    const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return {"ERR SYNTAX"};
    }
    const std::string &lang = tokens[1];
    const std::string &tag = tokens[2];
    if (lang != "*" && !valid_lang(lang)) {
        return {"ERR LANG"};
    }
    if (tag != "*" && !valid_tag(tag)) {
        return {"ERR TAGS"};
    }
    int low = 0;
    int high = 0;
    if (!parse_bound(tokens[3], low) || !parse_bound(tokens[4], high) ||
        low > high) {
        return {"ERR RANGE"};
    }
    return format_search(search_items(store, lang, tag, low, high));
}

std::vector<std::string> dispatch(Store &store, History &history,
    const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        if (tokens.size() != 6) {
            return {"ERR SYNTAX"};
        }
        if (!valid_id(tokens[1])) {
            return {"ERR ID"};
        }
        if (!valid_lang(tokens[2])) {
            return {"ERR LANG"};
        }
        int size = 0;
        int score = 0;
        std::vector<std::string> tags;
        if (!parse_size(tokens[3], size)) {
            return {"ERR SIZE"};
        }
        if (!parse_score(tokens[4], score)) {
            return {"ERR SCORE"};
        }
        if (!parse_tags(tokens[5], tags)) {
            return {"ERR TAGS"};
        }
        return add_item(store, history, tokens[1], tokens[2], size, score, tags);
    }
    if (cmd == "MOD") {
        if (tokens.size() != 5) {
            return {"ERR SYNTAX"};
        }
        if (!valid_id(tokens[1])) {
            return {"ERR ID"};
        }
        int size = 0;
        int score = 0;
        std::vector<std::string> tags;
        if (!parse_size(tokens[2], size)) {
            return {"ERR SIZE"};
        }
        if (!parse_score(tokens[3], score)) {
            return {"ERR SCORE"};
        }
        if (!parse_tags(tokens[4], tags)) {
            return {"ERR TAGS"};
        }
        return modify_item(store, history, tokens[1], size, score, tags);
    }
    if (cmd == "USE" || cmd == "DROP") {
        if (tokens.size() != 2) {
            return {"ERR SYNTAX"};
        }
        if (!valid_id(tokens[1])) {
            return {"ERR ID"};
        }
        if (cmd == "USE") {
            return use_item(store, history, tokens[1]);
        }
        return drop_item(store, history, tokens[1]);
    }
    if (cmd == "FIND") {
        return handle_find(store, tokens);
    }
    if (cmd == "RANK") {
        if (tokens.size() != 3) {
            return {"ERR SYNTAX"};
        }
        if (tokens[1] != "*" && !valid_tag(tokens[1])) {
            return {"ERR TAGS"};
        }
        int limit = 0;
        if (!parse_k(tokens[2], limit)) {
            return {"ERR K"};
        }
        return format_rank(rank_items(store, tokens[1], limit));
    }
    if (cmd == "STAT") {
        if (tokens.size() != 1) {
            return {"ERR SYNTAX"};
        }
        return {format_stats(catalog_stats(store))};
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR SYNTAX"};
        }
        std::string action = history.undo(store);
        if (action.empty()) {
            return {"ERR EMPTY"};
        }
        return {"OK UNDO " + action};
    }
    return {"ERR CMD"};
}

int run() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(store, history, tokens);
        for (const auto &row : out) {
            std::cout << row << "\n";
        }
    }
    return 0;
}

}

int main() {
    return app::run();
}
