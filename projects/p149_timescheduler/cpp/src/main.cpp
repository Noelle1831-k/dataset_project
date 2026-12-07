#include "app.hpp"

static std::vector<std::string> undoCommand(State &state,
                                            const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR ARG"};
    }
    std::string command;
    if (!undoHistory(state, command)) {
        return {"ERR EMPTY"};
    }
    return {"OK UNDO " + command};
}

static bool dispatch(State &state, const std::string &line,
                     std::vector<std::string> &output) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        output.clear();
        return false;
    }
    const std::string &command = tokens[0];
    if (command == "ADD") {
        output = addTask(state, tokens);
    } else if (command == "UPDATE") {
        output = updateTask(state, tokens);
    } else if (command == "DELETE") {
        output = deleteTask(state, tokens);
    } else if (command == "COMPLETE") {
        output = completeTask(state, tokens);
    } else if (command == "PLAN") {
        output = planDay(state, tokens);
    } else if (command == "RANK") {
        output = rankCommand(state, tokens);
    } else if (command == "STATS") {
        output = statsCommand(state, tokens);
    } else if (command == "UNDO") {
        output = undoCommand(state, tokens);
    } else if (command == "QUIT") {
        if (tokens.size() != 1) {
            output = {"ERR ARG"};
            return false;
        }
        output.clear();
        return true;
    } else {
        output = {"ERR UNKNOWN_CMD"};
    }
    return false;
}

int main(void) {
    State state = createState();
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::vector<std::string> output;
        bool quit = false;
        try {
            quit = dispatch(state, line, output);
        } catch (...) {
            output = {"ERR INTERNAL"};
            quit = false;
        }
        for (size_t index = 0; index < output.size(); index += 1) {
            std::cout << output[index] << '\n';
        }
        if (quit) {
            break;
        }
    }
    return 0;
}
