#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

static bool isMutation(const std::string &command) {
    return command == "ADD" || command == "LOG" || command == "UPD" || command == "DEL";
}

static Command parseMutation(const std::string &command, const std::vector<std::string> &tokens) {
    if (command == "ADD") {
        return parser::parseAdd(tokens);
    }
    if (command == "LOG") {
        return parser::parseLog(tokens);
    }
    if (command == "UPD") {
        return parser::parseUpd(tokens);
    }
    return parser::parseDel(tokens);
}

static std::vector<std::string> execute(Store &store, history::History &stack,
                                        const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    std::string command = tokens[0];
    if (isMutation(command)) {
        Command cmd = parseMutation(command, tokens);
        if (!cmd.error.empty()) {
            lines.push_back(cmd.error);
            return lines;
        }
        MutationResult result = mutations::dispatchMutation(store, command, cmd);
        if (!result.error.empty()) {
            lines.push_back(result.error);
            return lines;
        }
        if (result.hasRecord) {
            stack.push(result.record);
        }
        lines.push_back(result.message);
        return lines;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        lines.push_back(stack.undo(store));
        return lines;
    }
    if (command == "QUERY") {
        Command cmd = parser::parseQuery(tokens);
        if (!cmd.error.empty()) {
            lines.push_back(cmd.error);
            return lines;
        }
        return query::runQuery(store, cmd);
    }
    if (command == "PLAN") {
        Command cmd = parser::parsePlan(tokens);
        if (!cmd.error.empty()) {
            lines.push_back(cmd.error);
            return lines;
        }
        return ranking::runPlan(store, cmd.value);
    }
    if (command == "RANK") {
        Command cmd = parser::parseRank(tokens);
        if (!cmd.error.empty()) {
            lines.push_back(cmd.error);
            return lines;
        }
        return ranking::runRank(store, cmd.value);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        analytics::Summary summary = analytics::summarize(store);
        lines.push_back(analytics::formatStats(summary));
        return lines;
    }
    lines.push_back("ERR SYNTAX");
    return lines;
}

int main() {
    Store store;
    history::History stack;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (parser::isBlank(line)) {
            continue;
        }
        std::vector<std::string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = execute(store, stack, tokens);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
