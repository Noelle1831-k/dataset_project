#include "app.hpp"
#include <iostream>

namespace qc {

namespace {

std::vector<std::string> routeQuery(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return {errorLine("SYNTAX")};
    }
    std::string mode = tokens[1];
    if (mode == "ALL" || mode == "OPEN" || mode == "DONE") {
        if (tokens.size() != 2) {
            return {errorLine("SYNTAX")};
        }
        return queryList(state, mode);
    }
    if (mode == "CAT") {
        if (tokens.size() != 3) {
            return {errorLine("SYNTAX")};
        }
        if (!validText(tokens[2], MAX_CATEGORY)) {
            return {errorLine("ARG")};
        }
        return queryList(state, "CAT", tokens[2]);
    }
    if (mode == "ID") {
        if (tokens.size() != 3) {
            return {errorLine("SYNTAX")};
        }
        int questId = 0;
        if (!parseIntToken(tokens[2], 1, MAX_ID, questId)) {
            return {errorLine("ARG")};
        }
        std::vector<std::string> lines;
        if (!detailLines(state, questId, lines)) {
            return {errorLine("NO_QUEST")};
        }
        return lines;
    }
    return {errorLine("MODE")};
}

std::vector<std::string> runCommand(State &state, const std::vector<std::string> &tokens) {
    std::string command = commandOf(tokens);
    if (command == "INIT") {
        if (!countIs(tokens, 1)) {
            return {errorLine("SYNTAX")};
        }
        resetState(state);
        return {"OK INIT"};
    }
    if (command == "QUEST") {
        if (!countIs(tokens, 6)) {
            return {errorLine("SYNTAX")};
        }
        int questId = 0;
        int difficulty = 0;
        int reward = 0;
        if (!parseIntToken(tokens[1], 1, MAX_ID, questId) ||
            !parseIntToken(tokens[4], 1, 5, difficulty) ||
            !parseIntToken(tokens[5], 0, 10000, reward)) {
            return {errorLine("ARG")};
        }
        if (!validText(tokens[2], MAX_TITLE) || !validText(tokens[3], MAX_CATEGORY)) {
            return {errorLine("ARG")};
        }
        std::string code = createQuest(state, questId, tokens[2], tokens[3], difficulty, reward);
        if (!code.empty()) {
            return {errorLine(code)};
        }
        return {"OK QUEST " + std::to_string(questId)};
    }
    if (command == "OBJ") {
        if (!countIs(tokens, 4)) {
            return {errorLine("SYNTAX")};
        }
        int questId = 0;
        int weight = 0;
        if (!parseIntToken(tokens[1], 1, MAX_ID, questId) ||
            !parseIntToken(tokens[2], 1, 100, weight)) {
            return {errorLine("ARG")};
        }
        if (!validText(tokens[3], MAX_DESC)) {
            return {errorLine("ARG")};
        }
        std::string code = attachObjective(state, questId, weight, tokens[3]);
        if (!code.empty()) {
            return {errorLine(code)};
        }
        Quest *quest = findQuest(state, questId);
        return {"OK OBJ " + std::to_string(questId) + " " +
                std::to_string(quest->objectives.size())};
    }
    if (command == "DO") {
        if (!countIs(tokens, 3)) {
            return {errorLine("SYNTAX")};
        }
        int questId = 0;
        int index = 0;
        if (!parseIntToken(tokens[1], 1, MAX_ID, questId) ||
            !parseIntToken(tokens[2], 1, 1000, index)) {
            return {errorLine("ARG")};
        }
        std::string code = completeObjective(state, questId, index);
        if (!code.empty()) {
            return {errorLine(code)};
        }
        int progress = 0;
        std::string status;
        mutationResult(state, questId, progress, status);
        return {"OK DO " + std::to_string(questId) + " " + std::to_string(index) + " " +
                std::to_string(progress) + " " + status};
    }
    if (command == "UNDO") {
        if (!countIs(tokens, 1)) {
            return {errorLine("SYNTAX")};
        }
        Action entry;
        if (!undoAction(state, entry)) {
            return {errorLine("EMPTY")};
        }
        return {"OK UNDO " + entry.kind + " " + std::to_string(entry.id)};
    }
    if (command == "QUERY") {
        return routeQuery(state, tokens);
    }
    if (command == "RANK") {
        if (!countIs(tokens, 2)) {
            return {errorLine("SYNTAX")};
        }
        int limit = 0;
        if (!parseIntToken(tokens[1], 1, 500, limit)) {
            return {errorLine("ARG")};
        }
        return rankLines(state, limit);
    }
    if (command == "STATS") {
        if (!countIs(tokens, 1)) {
            return {errorLine("SYNTAX")};
        }
        return {statsLine(state)};
    }
    return {errorLine("SYNTAX")};
}

}

}

int main() {
    qc::State state = qc::newState();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = qc::tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        std::vector<std::string> output = qc::runCommand(state, tokens);
        for (const std::string &item : output) {
            std::cout << item << "\n";
        }
    }
    return 0;
}
