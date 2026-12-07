#include "app.hpp"

namespace history {

void push(State &state, std::vector<State> &stack) {
    if (static_cast<int>(stack.size()) >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    stack.push_back(state);
}

bool isMutating(const std::string &command) {
    if (command == "RECRUIT" || command == "TARGET") {
        return true;
    }
    return command == "PLAN" || command == "STEP";
}

std::vector<std::string> cmdUndo(State &state, const std::vector<std::string> &toks,
                                 std::vector<State> &stack) {
    std::vector<std::string> out;
    if (toks.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int count = 0;
    if (!parser::parseRange(toks[1], 1, 32, count)) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    if (stack.empty()) {
        out.push_back("ERR STATE");
        return out;
    }
    int used = 0;
    while (used < count && !stack.empty()) {
        State snap = stack.back();
        stack.pop_back();
        state = snap;
        used += 1;
    }
    out.push_back("OK UNDO " + std::to_string(used) + " tick " + std::to_string(state.tick));
    return out;
}

}
