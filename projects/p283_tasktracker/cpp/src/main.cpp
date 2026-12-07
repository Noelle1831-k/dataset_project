#include "app.hpp"

#include <iostream>

std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &parts) {
    const std::string &command = parts[0];
    if (command == "ADD") {
        return addTask(store, history, parts);
    }
    if (command == "UPDATE") {
        return updateTask(store, history, parts);
    }
    if (command == "DEL") {
        return deleteTask(store, history, parts);
    }
    if (command == "PROGRESS") {
        return setProgress(store, history, parts);
    }
    if (command == "UNDO") {
        return history.undo(store, parts);
    }
    if (command == "LIST") {
        return listTasks(store, parts);
    }
    if (command == "RANK") {
        return rankCommand(store, parts);
    }
    if (command == "SCHEDULE") {
        return scheduleCommand(store, parts);
    }
    if (command == "STATS") {
        return statsCommand(store, parts);
    }
    return "ERR UNKNOWN_CMD";
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            if (parts.size() == 1) {
                break;
            }
            std::cout << "ERR ARGS\n";
            continue;
        }
        std::string result = dispatch(store, history, parts);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
