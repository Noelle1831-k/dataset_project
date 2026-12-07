#include "app.hpp"

#include <iostream>

namespace layout {

namespace {

void dispatch(State &state, const std::vector<std::string> &tokens,
              std::vector<std::string> &out) {
    std::string name = command_name(tokens);
    if (name == "DEFINE") {
        apply_define(state, tokens, out);
        return;
    }
    if (name == "MOVE") {
        apply_move(state, tokens, out);
        return;
    }
    if (name == "RESIZE") {
        apply_resize(state, tokens, out);
        return;
    }
    if (name == "ALIGN") {
        apply_align(state, tokens, out);
        return;
    }
    if (name == "SELECT") {
        apply_select(state, tokens, out);
        return;
    }
    if (name == "TOP") {
        apply_top(state, tokens, out);
        return;
    }
    if (name == "GRID") {
        apply_grid(state, tokens, out);
        return;
    }
    if (name == "STATS") {
        apply_stats(state, tokens, out);
        return;
    }
    if (name == "EXPORT") {
        apply_export(state, tokens, out);
        return;
    }
    if (name == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARG");
            return;
        }
        std::string reverted = history_undo(state);
        if (reverted.empty()) {
            out.push_back("ERR EMPTY");
            return;
        }
        out.push_back("OK UNDO " + reverted);
        return;
    }
    out.push_back("ERR UNKNOWN");
}

}  // namespace

int run_stream(std::istream &input, std::ostream &output) {
    State state = new_state();
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens;
        tokenize(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        std::string name = command_name(tokens);
        if (name == "QUIT" || name == "EXIT") {
            break;
        }
        std::vector<std::string> out;
        dispatch(state, tokens, out);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            output << out[i] << '\n';
        }
    }
    output.flush();
    return 0;
}

}  // namespace layout

int main() {
    return layout::run_stream(std::cin, std::cout);
}
