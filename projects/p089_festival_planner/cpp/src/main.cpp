#include "app.hpp"
#include <iostream>

static std::vector<std::string> handle(Festival &state, History &hist,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.empty()) {
        return out;
    }
    std::string command = upper_text(tokens[0]);
    size_t argc = tokens.size() - 1;
    if (command == "INIT") {
        if (argc != 1) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        OptionalInt budget = parse_int(tokens[1]);
        if (!budget.ok || budget.value < 0 || budget.value > MAX_BUDGET) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        state.reset(budget.value);
        hist.clear();
        out.push_back("OK init budget=" + std::to_string(budget.value));
    } else if (command == "BOOK") {
        if (argc != 5 || !valid_id(tokens[1]) || !valid_genre(tokens[2])) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        out.push_back(book(state, hist, tokens[1], tokens[2],
                           parse_int(tokens[3]), parse_int(tokens[4]), parse_int(tokens[5])));
    } else if (command == "CANCEL") {
        if (argc != 1 || !valid_id(tokens[1])) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        out.push_back(cancel(state, hist, tokens[1]));
    } else if (command == "PRICE") {
        if (argc != 1) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        out.push_back(set_price(state, hist, parse_int(tokens[1])));
    } else if (command == "STEP") {
        if (argc != 1) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        return step(state, hist, parse_int(tokens[1]));
    } else if (command == "UNDO") {
        if (argc != 0) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        out.push_back(hist.undo(state));
    } else if (command == "LIST") {
        if (argc == 0) {
            return list_lines(state, false, "");
        }
        if (argc == 1 && valid_genre(tokens[1])) {
            return list_lines(state, true, tokens[1]);
        }
        out.push_back("ERR E_ARGS");
    } else if (command == "TOP") {
        if (argc != 1) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        OptionalInt limit = parse_int(tokens[1]);
        if (!limit.ok || limit.value < 1 || limit.value > SLOT_COUNT) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        return top_lines(state, limit.value);
    } else if (command == "STATS") {
        if (argc != 0) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        return stats_lines(state);
    } else if (command == "STATE") {
        if (argc != 0) {
            out.push_back("ERR E_ARGS");
            return out;
        }
        out.push_back(state_line(state));
    } else {
        out.push_back("ERR E_CMD");
    }
    return out;
}

int main(void) {
    Festival state;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_text(tokens[0]) == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::printf("ERR E_ARGS\n");
            continue;
        }
        std::vector<std::string> out = handle(state, hist, tokens);
        for (size_t i = 0; i < out.size(); ++i) {
            std::printf("%s\n", out[i].c_str());
        }
    }
    return 0;
}
