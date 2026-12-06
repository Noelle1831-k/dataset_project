#include "app.hpp"

#include <iostream>

namespace {

std::vector<std::string> dispatch(Store &store, History &journal,
                                  const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD_RESTAURANT") {
        if (!arity(tokens, 6, 6)) {
            return {"ERR ARGS"};
        }
        MutResult out = add_restaurant(store, tokens);
        if (!out.ok) {
            return {"ERR " + out.err};
        }
        journal.record("RESTAURANT", tokens[1], nullptr);
        return {out.line};
    }
    if (cmd == "ADD_DISH") {
        if (!arity(tokens, 7, 7)) {
            return {"ERR ARGS"};
        }
        MutResult out = add_dish(store, tokens);
        if (!out.ok) {
            return {"ERR " + out.err};
        }
        journal.record("DISH", tokens[1], nullptr);
        return {out.line};
    }
    if (cmd == "ADD_USER") {
        if (!arity(tokens, 5, 5)) {
            return {"ERR ARGS"};
        }
        MutResult out = add_user(store, tokens);
        if (!out.ok) {
            return {"ERR " + out.err};
        }
        journal.record("USER", tokens[1], nullptr);
        return {out.line};
    }
    if (cmd == "ORDER") {
        if (!arity(tokens, 6, 6)) {
            return {"ERR ARGS"};
        }
        MutResult out = place_order(store, tokens);
        if (!out.ok) {
            return {"ERR " + out.err};
        }
        journal.record("ORDER", tokens[1], &out.payload);
        return {out.line};
    }
    if (cmd == "CANCEL") {
        if (!arity(tokens, 2, 2)) {
            return {"ERR ARGS"};
        }
        MutResult out = cancel_order(store, tokens);
        if (!out.ok) {
            return {"ERR " + out.err};
        }
        journal.record("CANCEL", tokens[1], &out.payload);
        return {out.line};
    }
    if (cmd == "MENU") {
        if (!arity(tokens, 2, 4)) {
            return {"ERR ARGS"};
        }
        if (!valid_token(tokens[1])) {
            return {"ERR BAD_ID"};
        }
        int max_price = 99999;
        int limit = 50;
        if (tokens.size() >= 3) {
            NumCheck price = check_int(tokens[2], 0, 99999);
            if (!price.ok) {
                return {"ERR " + price.err};
            }
            max_price = price.value;
        }
        if (tokens.size() == 4) {
            NumCheck cap = check_int(tokens[3], 1, 50);
            if (!cap.ok) {
                return {"ERR " + cap.err};
            }
            limit = cap.value;
        }
        if (store.restaurant(tokens[1]) == nullptr) {
            return {"ERR NO_RESTAURANT"};
        }
        std::vector<std::string> rows = menu_lines(store, tokens[1], max_price, limit);
        rows.push_back("END " + std::to_string(static_cast<int>(rows.size())));
        return rows;
    }
    if (cmd == "RECOMMEND") {
        if (!arity(tokens, 3, 3)) {
            return {"ERR ARGS"};
        }
        if (!valid_token(tokens[1])) {
            return {"ERR BAD_ID"};
        }
        NumCheck k = check_int(tokens[2], 1, 20);
        if (!k.ok) {
            return {"ERR " + k.err};
        }
        User *guest = store.user(tokens[1]);
        if (guest == nullptr) {
            return {"ERR NO_USER"};
        }
        std::vector<std::string> rows = recommend_lines(store, *guest, k.value);
        rows.push_back("END " + std::to_string(static_cast<int>(rows.size())));
        return rows;
    }
    if (cmd == "KIT") {
        if (!arity(tokens, 4, 4)) {
            return {"ERR ARGS"};
        }
        if (!valid_token(tokens[1])) {
            return {"ERR BAD_ID"};
        }
        NumCheck weeks = check_int(tokens[2], 1, 8);
        if (!weeks.ok) {
            return {"ERR " + weeks.err};
        }
        NumCheck budget = check_int(tokens[3], 0, 1000000);
        if (!budget.ok) {
            return {"ERR " + budget.err};
        }
        if (store.user(tokens[1]) == nullptr) {
            return {"ERR NO_USER"};
        }
        return kit_lines(store, weeks.value, budget.value);
    }
    if (cmd == "STATS") {
        if (!arity(tokens, 1, 1)) {
            return {"ERR ARGS"};
        }
        return stats_lines(store, journal);
    }
    if (cmd == "UNDO") {
        if (!arity(tokens, 1, 1)) {
            return {"ERR ARGS"};
        }
        std::string line;
        std::string err = journal.undo(store, line);
        if (!err.empty()) {
            return {"ERR " + err};
        }
        return {line};
    }
    return {"ERR UNKNOWN"};
}
}

int main(void) {
    Store store;
    History journal;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(store, journal, tokens);
        for (const auto &line : lines) {
            std::cout << line << "\n";
        }
    }
    return 0;
}
