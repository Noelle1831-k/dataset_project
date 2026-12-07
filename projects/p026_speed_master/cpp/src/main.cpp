#include "app.hpp"

#include <iostream>

namespace sm {

std::vector<std::string> cmdUndo(Store &store, UndoStack &stack,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> reply;
    if (tokens.size() != 1) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    return stack.rewind(store);
}

std::vector<std::string> dispatch(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> reply;
    std::string name = commandName(tokens);
    if (name.empty()) {
        return reply;
    }
    if (name == "QUIT") {
        return reply;
    }
    if (name == "CAR") {
        return cmdCar(store, stack, tokens);
    }
    if (name == "TRACK") {
        return cmdTrack(store, stack, tokens);
    }
    if (name == "RUN") {
        return cmdRun(store, stack, tokens);
    }
    if (name == "UNDO") {
        return cmdUndo(store, stack, tokens);
    }
    if (name == "BEST") {
        return cmdBest(store, stack, tokens);
    }
    if (name == "QUERY") {
        return cmdQuery(store, stack, tokens);
    }
    if (name == "STATS") {
        return cmdStats(store, stack, tokens);
    }
    reply.push_back("ERR UNKNOWN");
    return reply;
}

int serve() {
    Store store;
    UndoStack stack;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!tokenize(line, tokens)) {
            continue;
        }
        std::string name = commandName(tokens);
        std::vector<std::string> reply = dispatch(store, stack, tokens);
        if (name == "QUIT") {
            return 0;
        }
        for (std::size_t i = 0; i < reply.size(); i += 1) {
            std::cout << reply[i] << "\n";
        }
    }
    return 0;
}

}  // namespace sm

int main(void) {
    return sm::serve();
}
