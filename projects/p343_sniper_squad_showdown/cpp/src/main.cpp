#include "app.hpp"

static std::string upperWord(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}

static bool runLine(State &state, std::vector<State> &stack,
                    const std::string &line, std::vector<std::string> &out) {
    std::vector<std::string> toks = parser::tokenize(line);
    if (toks.empty()) {
        return true;
    }
    std::string cmd = upperWord(toks[0]);
    if (cmd == "QUIT") {
        return false;
    }
    if (cmd == "INIT") {
        out = mutations::cmdInit(state, toks);
        return true;
    }
    if (cmd == "UNDO") {
        out = history::cmdUndo(state, toks, stack);
        return true;
    }
    bool snapshotted = false;
    if (history::isMutating(cmd)) {
        history::push(state, stack);
        snapshotted = true;
    }
    bool known = true;
    if (cmd == "RECRUIT") {
        out = mutations::cmdRecruit(state, toks);
    } else if (cmd == "TARGET") {
        out = mutations::cmdTarget(state, toks);
    } else if (cmd == "PLAN") {
        out = mutations::cmdPlan(state, toks);
    } else if (cmd == "STEP") {
        out = mutations::cmdStep(state, toks);
    } else if (cmd == "QUERY") {
        out = query::dispatch(state, toks);
    } else {
        known = false;
    }
    if (!known) {
        if (snapshotted) {
            stack.pop_back();
        }
        out.clear();
        out.push_back("ERR UNKNOWN");
        return true;
    }
    if (snapshotted && !stack.empty() && !out.empty() && out[0].compare(0, 4, "ERR ") == 0) {
        stack.pop_back();
    }
    return true;
}

int main(void) {
    State state = store::newState();
    std::vector<State> stack;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> out;
        bool alive = runLine(state, stack, line, out);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::printf("%s\n", out[i].c_str());
        }
        if (!alive) {
            break;
        }
    }
    return 0;
}
