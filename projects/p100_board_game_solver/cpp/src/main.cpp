#include "app.hpp"

#include <iostream>

Lines dispatch(GameState &state, const Lines &tokens) {
    Lines out;
    const std::string name = command_of(tokens);
    if (name == "INIT") {
        return cmd_init(state, tokens);
    }
    if (name == "SEED") {
        return cmd_seed(state, tokens);
    }
    if (name == "ADD") {
        return cmd_add(state, tokens);
    }
    if (name == "MOVE") {
        return cmd_move(state, tokens);
    }
    if (name == "ACT") {
        return cmd_act(state, tokens);
    }
    if (name == "UNDO") {
        return cmd_undo(state, tokens);
    }
    if (name == "QUERY") {
        return cmd_query(state, tokens);
    }
    if (name == "CELLS") {
        return cmd_cells(state, tokens);
    }
    if (name == "EVAL") {
        return cmd_eval(state, tokens);
    }
    if (name == "RANK") {
        return cmd_rank(state, tokens);
    }
    if (name == "STATS") {
        return cmd_stats(state, tokens);
    }
    out.push_back("ERR UNKNOWN");
    return out;
}

bool run_stream(const std::string &text, GameState &state) {
    std::string line;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t stop = text.find('\n', start);
        if (stop == std::string::npos) {
            line = text.substr(start);
        } else {
            line = text.substr(start, stop - start);
        }
        Lines tokens = tokenize(line);
        if (!tokens.empty()) {
            if (command_of(tokens) == "QUIT") {
                if (tokens.size() != 1) {
                    std::cout << "ERR SYNTAX\n";
                }
                return true;
            }
            Lines produced = dispatch(state, tokens);
            for (std::size_t index = 0; index < produced.size(); ++index) {
                std::cout << produced[index] << "\n";
            }
        }
        if (stop == std::string::npos) {
            break;
        }
        start = stop + 1;
    }
    return false;
}

int main(void) {
    GameState state = new_state();
    std::string text;
    std::string line;
    while (std::getline(std::cin, line)) {
        text += line;
        text += "\n";
    }
    run_stream(text, state);
    return 0;
}
