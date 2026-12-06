#include "app.hpp"

#include <cctype>

namespace parser {

bool isBlank(const std::string &line) {
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseBounded(const std::string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        value = value * 10 + (token[i] - '0');
        if (value > 100000000LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool ok = std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool validSkill(const std::string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        if (!std::isalpha(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    return true;
}

Command parseAdd(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() != 5) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!validId(tokens[1]) || !validSkill(tokens[2])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    int minutes = 0;
    int priority = 0;
    if (!parseBounded(tokens[3], 1, 1440, minutes) ||
        !parseBounded(tokens[4], 1, 5, priority)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    cmd.sid = tokens[1];
    cmd.skill = tokens[2];
    cmd.minutes = minutes;
    cmd.priority = priority;
    return cmd;
}

Command parseLog(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() != 3) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!validId(tokens[1])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    if (!parseBounded(tokens[2], 1, 1440, cmd.minutes)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    cmd.sid = tokens[1];
    return cmd;
}

Command parseUpd(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() != 4) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!validId(tokens[1])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    if (!parseBounded(tokens[2], 1, 1440, cmd.minutes) ||
        !parseBounded(tokens[3], 1, 5, cmd.priority)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    cmd.sid = tokens[1];
    return cmd;
}

Command parseDel(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() != 2) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!validId(tokens[1])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    cmd.sid = tokens[1];
    return cmd;
}

Command parseQuery(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() == 2) {
        if (!validSkill(tokens[1])) {
            cmd.error = "ERR ARG";
            return cmd;
        }
        cmd.skill = tokens[1];
        cmd.value = 1;
        return cmd;
    }
    if (tokens.size() == 3) {
        if (!validSkill(tokens[1])) {
            cmd.error = "ERR ARG";
            return cmd;
        }
        if (!parseBounded(tokens[2], 1, 5, cmd.value)) {
            cmd.error = "ERR RANGE";
            return cmd;
        }
        cmd.skill = tokens[1];
        return cmd;
    }
    cmd.error = "ERR SYNTAX";
    return cmd;
}

Command parsePlan(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() != 2) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!parseBounded(tokens[1], 0, 100000, cmd.value)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    return cmd;
}

Command parseRank(const std::vector<std::string> &tokens) {
    Command cmd;
    if (tokens.size() != 2) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!parseBounded(tokens[1], 1, 100, cmd.value)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    return cmd;
}

}
