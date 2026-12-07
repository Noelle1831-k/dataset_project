#include "app.hpp"

#include <iostream>

bool dispatch(State &state, const std::vector<std::string> &tokens,
              std::vector<std::string> &rows, std::string &error) {
    std::string command;
    if (!parse_identifier(tokens[0], 1, 8, command)) {
        error = "SYNTAX";
        return false;
    }
    if (command == "ADD") {
        if (tokens.size() != 7) {
            error = "SYNTAX";
            return false;
        }
        int id = 0;
        int qty = 0;
        std::string name;
        std::string cond;
        std::string folder;
        std::vector<std::string> tags;
        if (!parse_integer(tokens[1], 1, 9999, id) ||
            !parse_identifier(tokens[2], 1, 18, name) ||
            !parse_integer(tokens[3], 1, 99, qty) ||
            !parse_identifier(tokens[5], 1, 12, folder)) {
            error = "ARG";
            return false;
        }
        if (!parse_condition(tokens[4], cond)) {
            error = "DOMAIN";
            return false;
        }
        if (!parse_tags(tokens[6], tags, error)) {
            return false;
        }
        long long value = 0;
        if (!add_card(state, id, name, qty, cond, folder, tags, value, error)) {
            return false;
        }
        rows.push_back("OK ADD " + std::to_string(id) + " " + std::to_string(value));
        return true;
    }
    if (command == "UPDATE") {
        int id = 0;
        std::string field;
        std::string value;
        if (!parse_update_args(std::vector<std::string>(tokens.begin() + 1, tokens.end()),
                               id, field, value, error)) {
            return false;
        }
        if (!update_card(state, id, field, value, error)) {
            return false;
        }
        rows.push_back("OK UPDATE " + std::to_string(id));
        return true;
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2) {
            error = "SYNTAX";
            return false;
        }
        int id = 0;
        if (!parse_integer(tokens[1], 1, 9999, id)) {
            error = "ARG";
            return false;
        }
        if (!remove_card(state, id, error)) {
            return false;
        }
        rows.push_back("OK REMOVE " + std::to_string(id));
        return true;
    }
    if (command == "SEARCH") {
        SearchFilter filter;
        if (!parse_search_args(std::vector<std::string>(tokens.begin() + 1, tokens.end()),
                               filter, error)) {
            return false;
        }
        std::vector<Card> cards = search_cards(state, filter);
        rows.push_back("RESULT " + std::to_string(cards.size()));
        for (const Card &card : cards) {
            rows.push_back(format_card(card));
        }
        return true;
    }
    if (command == "RANK") {
        int count = 0;
        std::string key;
        if (!parse_rank_args(std::vector<std::string>(tokens.begin() + 1, tokens.end()),
                             count, key, error)) {
            return false;
        }
        std::vector<Card> cards = rank_cards(state, count, key);
        rows.push_back("RANK " + std::to_string(cards.size()));
        for (std::size_t index = 0; index < cards.size(); index += 1) {
            rows.push_back(std::to_string(index + 1) + " " +
                           std::to_string(cards[index].id) + " " +
                           cards[index].name + " " + metric_text(cards[index], key));
        }
        return true;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            error = "SYNTAX";
            return false;
        }
        rows = format_stats(compute_stats(state));
        return true;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            error = "SYNTAX";
            return false;
        }
        std::string kind;
        int id = 0;
        if (!undo_last(state, kind, id)) {
            error = "EMPTY";
            return false;
        }
        rows.push_back("UNDO " + kind + " " + std::to_string(id));
        return true;
    }
    error = "SYNTAX";
    return false;
}

int main(void) {
    State state;
    init_state(state);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_words(line);
        if (tokens.empty()) {
            continue;
        }
        std::string quit_word;
        if (parse_identifier(tokens[0], 1, 8, quit_word) &&
            quit_word == "QUIT" && tokens.size() == 1) {
            break;
        }
        std::vector<std::string> rows;
        std::string error;
        if (!dispatch(state, tokens, rows, error)) {
            std::cout << "ERR " << error << "\n";
            continue;
        }
        for (const std::string &row : rows) {
            std::cout << row << "\n";
        }
    }
    return 0;
}
