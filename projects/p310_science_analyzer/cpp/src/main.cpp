#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatchCommand(Store &store, History &history,
                                         const std::vector<std::string> &tokens) {
    std::string command = commandName(tokens[0]);
    if (command == "ADD") {
        if (!arityOk(tokens, 4)) {
            return {"ERR SYNTAX"};
        }
        if (!isIdentifier(tokens[1])) {
            return {"ERR ID"};
        }
        if (!isMetric(tokens[2])) {
            return {"ERR METRIC"};
        }
        long long value = 0;
        if (!parseInteger(tokens[3], value)) {
            return {"ERR VALUE"};
        }
        return mutateAdd(store, history, tokens[1], normalizeMetric(tokens[2]), value);
    }
    if (command == "UPDATE") {
        if (!arityOk(tokens, 3)) {
            return {"ERR SYNTAX"};
        }
        if (!isIdentifier(tokens[1])) {
            return {"ERR ID"};
        }
        long long value = 0;
        if (!parseInteger(tokens[2], value)) {
            return {"ERR VALUE"};
        }
        return mutateUpdate(store, history, tokens[1], value);
    }
    if (command == "DEL") {
        if (!arityOk(tokens, 2)) {
            return {"ERR SYNTAX"};
        }
        if (!isIdentifier(tokens[1])) {
            return {"ERR ID"};
        }
        return mutateDelete(store, history, tokens[1]);
    }
    if (command == "UNDO") {
        if (!arityOk(tokens, 1)) {
            return {"ERR SYNTAX"};
        }
        return mutateUndo(store, history);
    }
    if (command == "LIST") {
        if (!arityOk(tokens, 2)) {
            return {"ERR SYNTAX"};
        }
        if (!isMetric(tokens[1])) {
            return {"ERR METRIC"};
        }
        return queryList(store, normalizeMetric(tokens[1]));
    }
    if (command == "STATS") {
        if (!arityOk(tokens, 2)) {
            return {"ERR SYNTAX"};
        }
        if (!isMetric(tokens[1])) {
            return {"ERR METRIC"};
        }
        return analyticsStats(store, normalizeMetric(tokens[1]));
    }
    if (command == "RANK") {
        if (!arityOk(tokens, 3)) {
            return {"ERR SYNTAX"};
        }
        if (!isMetric(tokens[1])) {
            return {"ERR METRIC"};
        }
        long long count = 0;
        if (!parseInteger(tokens[2], count, 0, 1000)) {
            return {"ERR ARG"};
        }
        return queryRank(store, normalizeMetric(tokens[1]), count);
    }
    if (command == "OUTLIERS") {
        if (!arityOk(tokens, 3)) {
            return {"ERR SYNTAX"};
        }
        if (!isMetric(tokens[1])) {
            return {"ERR METRIC"};
        }
        long long factor = 0;
        if (!parseInteger(tokens[2], factor, 0, 100)) {
            return {"ERR ARG"};
        }
        return analyticsOutliers(store, normalizeMetric(tokens[1]), factor);
    }
    if (command == "REPORT") {
        if (!arityOk(tokens, 1)) {
            return {"ERR SYNTAX"};
        }
        return analyticsReport(store);
    }
    return {"ERR COMMAND"};
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (commandName(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> output = dispatchCommand(store, history, tokens);
        for (const std::string &text : output) {
            std::cout << text << '\n';
        }
    }
    return 0;
}
