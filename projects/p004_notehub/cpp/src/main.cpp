#include "app.hpp"
#include <iostream>

std::string executeCommand(Store &store, History &history,
                           const std::vector<std::string> &parts) {
    std::string command = commandName(parts);
    Outcome outcome;
    if (command == "ADD") {
        outcome = addNote(store, parts);
    } else if (command == "UPDATE") {
        outcome = updateNote(store, parts);
    } else if (command == "DEL") {
        outcome = deleteNote(store, parts);
    } else if (command == "BATCH") {
        outcome = batchUpdate(store, parts);
    } else if (command == "UNDO") {
        if (parts.size() != 1) {
            return "ERR ARGS";
        }
        return history.undo(store);
    } else if (command == "QUERY") {
        return renderQuery(store, parts);
    } else if (command == "TOP") {
        return renderTop(store, parts);
    } else if (command == "STATS") {
        if (parts.size() != 1) {
            return "ERR ARGS";
        }
        return summarize(store);
    } else {
        return "ERR UNKNOWN";
    }
    if (outcome.hasRecord) {
        history.remember(outcome.record);
    }
    return outcome.message;
}

int main(void) {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = splitLine(line);
        if (parts.empty()) {
            continue;
        }
        if (commandName(parts) == "QUIT") {
            break;
        }
        std::cout << executeCommand(store, history, parts) << "\n";
    }
    return 0;
}
