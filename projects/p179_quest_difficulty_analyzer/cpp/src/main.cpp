#include "app.hpp"

std::vector<std::string> runCommand(const std::vector<std::string> &tokens,
                                    Roster &roster, UndoStack &undo) {
    std::vector<std::string> output;
    if (tokens.empty()) {
        return output;
    }
    const std::string &command = tokens[0];
    if (command == "ADD") {
        if (tokens.size() != 5) {
            output.push_back(ERR_ARGS);
            return output;
        }
        if (!validId(tokens[1])) {
            output.push_back(ERR_ID);
            return output;
        }
        int enemy = 0;
        int skill = 0;
        int time = 0;
        if (!parseParams(tokens, 2, enemy, skill, time)) {
            output.push_back(ERR_NUM);
            return output;
        }
        if (!inParamRange(enemy, skill, time)) {
            output.push_back(ERR_RANGE);
            return output;
        }
        Quest created;
        std::string code = addQuest(roster, undo, tokens[1], enemy, skill, time, created);
        if (code != "OK") {
            output.push_back(code);
            return output;
        }
        int score = questScore(created);
        std::ostringstream line;
        line << "OK ADD " << tokens[1] << " " << score << " " << questGrade(score);
        output.push_back(line.str());
        return output;
    }
    if (command == "UPDATE") {
        if (tokens.size() != 5) {
            output.push_back(ERR_ARGS);
            return output;
        }
        if (!validId(tokens[1])) {
            output.push_back(ERR_ID);
            return output;
        }
        int enemy = 0;
        int skill = 0;
        int time = 0;
        if (!parseParams(tokens, 2, enemy, skill, time)) {
            output.push_back(ERR_NUM);
            return output;
        }
        if (!inParamRange(enemy, skill, time)) {
            output.push_back(ERR_RANGE);
            return output;
        }
        Quest changed;
        std::string code = updateQuest(roster, undo, tokens[1], enemy, skill, time, changed);
        if (code != "OK") {
            output.push_back(code);
            return output;
        }
        int score = questScore(changed);
        std::ostringstream line;
        line << "OK UPDATE " << tokens[1] << " " << score << " " << questGrade(score);
        output.push_back(line.str());
        return output;
    }
    if (command == "DEL") {
        if (tokens.size() != 2) {
            output.push_back(ERR_ARGS);
            return output;
        }
        if (!validId(tokens[1])) {
            output.push_back(ERR_ID);
            return output;
        }
        std::string code = deleteQuest(roster, undo, tokens[1]);
        if (code != "OK") {
            output.push_back(code);
            return output;
        }
        output.push_back("OK DEL " + tokens[1]);
        return output;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            output.push_back(ERR_ARGS);
            return output;
        }
        std::string action;
        std::string qid;
        if (!historyRevert(undo, roster, action, qid)) {
            output.push_back(ERR_HISTORY);
            return output;
        }
        output.push_back("OK UNDO " + action + " " + qid);
        return output;
    }
    if (command == "RATE") {
        if (tokens.size() != 2) {
            output.push_back(ERR_ARGS);
            return output;
        }
        if (!validId(tokens[1])) {
            output.push_back(ERR_ID);
            return output;
        }
        output.push_back(rateQuest(roster, tokens[1]));
        return output;
    }
    if (command == "TOP") {
        if (tokens.size() != 2 && tokens.size() != 3) {
            output.push_back(ERR_ARGS);
            return output;
        }
        int width = 0;
        if (!positiveK(tokens[1], width)) {
            output.push_back(ERR_K);
            return output;
        }
        std::string grade = "ALL";
        if (tokens.size() == 3) {
            if (!validGrade(tokens[2])) {
                output.push_back(ERR_GRADE);
                return output;
            }
            grade = tokens[2];
        }
        return topLines(roster, width, grade);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            output.push_back(ERR_ARGS);
            return output;
        }
        output.push_back(statsLine(roster));
        return output;
    }
    output.push_back(ERR_UNKNOWN);
    return output;
}

int main() {
    Roster roster;
    UndoStack undo;
    std::string input;
    while (std::getline(std::cin, input)) {
        std::vector<std::string> tokens = splitLine(input);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << ERR_ARGS << '\n';
            continue;
        }
        std::vector<std::string> output = runCommand(tokens, roster, undo);
        for (std::size_t i = 0; i < output.size(); ++i) {
            std::cout << output[i] << '\n';
        }
    }
    return 0;
}
