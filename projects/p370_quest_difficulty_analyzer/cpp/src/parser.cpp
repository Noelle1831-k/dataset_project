#include "app.hpp"

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return ch == '\v' || ch == '\f';
}

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (isSpaceChar(ch)) {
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

bool parseUInt(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (value > 1000000000LL) {
            return false;
        }
        value = value * 10 + digit;
        if (value > 1000000000LL) {
            return false;
        }
    }
    out = value;
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool inRangeLL(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool parseQuestParams(const std::vector<std::string> &tokens, QuestParams &out) {
    if (tokens.size() != 3) {
        return false;
    }
    long long enemy = 0;
    long long skills = 0;
    long long limit = 0;
    if (!parseUInt(tokens[0], enemy)) {
        return false;
    }
    if (!parseUInt(tokens[1], skills)) {
        return false;
    }
    if (!parseUInt(tokens[2], limit)) {
        return false;
    }
    out.enemy = enemy;
    out.skills = skills;
    out.limit = limit;
    return true;
}

bool paramsInRange(const QuestParams &params) {
    if (!inRangeLL(params.enemy, 0, MAX_ENEMY)) {
        return false;
    }
    if (!inRangeLL(params.skills, 0, MAX_SKILLS)) {
        return false;
    }
    return inRangeLL(params.limit, MIN_TIME, MAX_TIME);
}
