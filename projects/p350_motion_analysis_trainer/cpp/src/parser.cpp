#include "app.hpp"

static const char *const SPORT_NAMES[SPORT_COUNT] = {"run", "swim", "jump", "lift"};

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace((unsigned char)line[i]) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::string token;
        while (i < line.size() && std::isspace((unsigned char)line[i]) == 0) {
            token.push_back(line[i]);
            i += 1;
        }
        out.push_back(token);
    }
    return out;
}

bool parseIntegerRaw(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    out = (int)(sign * (int)value);
    return true;
}

ParseResult parseId(const std::string &tok) {
    int value = 0;
    if (!parseIntegerRaw(tok, value)) {
        return {"SYNTAX", 0};
    }
    if (value < 1 || value > MAX_ID) {
        return {"ID_RANGE", 0};
    }
    return {"", value};
}

ParseResult parseScore(const std::string &tok) {
    int value = 0;
    if (!parseIntegerRaw(tok, value)) {
        return {"SYNTAX", 0};
    }
    if (value < 0 || value > MAX_SCORE) {
        return {"RANGE", 0};
    }
    return {"", value};
}

ParseResult parseFrames(const std::string &tok) {
    int value = 0;
    if (!parseIntegerRaw(tok, value)) {
        return {"SYNTAX", 0};
    }
    if (value < 0 || value > MAX_FRAMES) {
        return {"RANGE", 0};
    }
    return {"", value};
}

ParseResult parseSport(const std::string &tok) {
    for (int i = 0; i < SPORT_COUNT; i += 1) {
        if (tok == SPORT_NAMES[i]) {
            return {"", i};
        }
    }
    return {"SPORT", -1};
}

ParseResult parseBudget(const std::string &tok) {
    int value = 0;
    if (!parseIntegerRaw(tok, value)) {
        return {"SYNTAX", 0};
    }
    if (value < 0 || value > MAX_BUDGET) {
        return {"RANGE", 0};
    }
    return {"", value};
}

bool validAthlete(const std::string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

std::string sportAt(int index) {
    if (index < 0 || index >= SPORT_COUNT) {
        return "";
    }
    return SPORT_NAMES[index];
}
