#include "app.hpp"

static std::vector<std::string> dispatch(Store &store, History &history,
                                         const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return std::vector<std::string>(1, addItem(store, history, args));
    }
    if (command == "EDIT") {
        return std::vector<std::string>(1, editItem(store, history, args));
    }
    if (command == "DEL") {
        return std::vector<std::string>(1, deleteItem(store, history, args));
    }
    if (command == "SEARCH") {
        return runSearch(store, args);
    }
    if (command == "RANK") {
        return runRank(store, args);
    }
    if (command == "STATS") {
        return runStats(store, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return std::vector<std::string>(1, "ERR ARG");
        }
        std::string action = history.undo(store);
        if (action.empty()) {
            return std::vector<std::string>(1, "ERR UNDO");
        }
        return std::vector<std::string>(1, "OK UNDO " + action);
    }
    return std::vector<std::string>(1, "ERR CMD");
}

int main(void) {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << "ERR ARG\n";
            continue;
        }
        std::vector<std::string> lines;
        try {
            lines = dispatch(store, history, tokens);
        } catch (...) {
            lines = std::vector<std::string>(1, "ERR ARG");
        }
        for (std::size_t index = 0; index < lines.size(); index += 1) {
            std::cout << lines[index] << "\n";
        }
    }
    return 0;
}
