#include "app.hpp"

const char *const CATEGORIES[6] = {"greeting", "dining", "transport",
                                   "shopping", "emergency", "custom"};
const char *const GOALS[4] = {"travel", "fluency", "business", "exam"};
const char *const FIELDS[4] = {"cat", "level", "mastery", "text"};

bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isAlphaChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

bool isIdent(const std::string &tok) {
    if (tok.empty() || static_cast<int>(tok.size()) > MAX_IDENT) {
        return false;
    }
    if (!isAlphaChar(tok[0]) && !isDigitChar(tok[0])) {
        return false;
    }
    std::size_t i = 1;
    while (i < tok.size()) {
        char ch = tok[i];
        if (isAlphaChar(ch) || isDigitChar(ch) || ch == '_' || ch == '-') {
            i += 1;
            continue;
        }
        return false;
    }
    return true;
}

bool isTextToken(const std::string &tok) {
    if (tok.empty() || static_cast<int>(tok.size()) > MAX_TEXT) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (isAlphaChar(ch) || isDigitChar(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseIntToken(const std::string &tok, int &value) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start == tok.size()) {
        return false;
    }
    long long acc = 0;
    std::size_t cursor = start;
    while (cursor < tok.size()) {
        if (!isDigitChar(tok[cursor])) {
            return false;
        }
        acc = acc * 10 + (tok[cursor] - '0');
        if (acc > 2147483648LL) {
            return false;
        }
        cursor += 1;
    }
    if (tok[0] == '-') {
        acc = -acc;
    }
    if (acc < -2147483648LL || acc > 2147483647LL) {
        return false;
    }
    value = static_cast<int>(acc);
    return true;
}

int categoryIndex(const std::string &tok) {
    for (int i = 0; i < 6; i += 1) {
        if (tok == CATEGORIES[i]) {
            return i;
        }
    }
    return -1;
}

int goalIndex(const std::string &tok) {
    for (int i = 0; i < 4; i += 1) {
        if (tok == GOALS[i]) {
            return i;
        }
    }
    return -1;
}

int fieldIndex(const std::string &tok) {
    for (int i = 0; i < 4; i += 1) {
        if (tok == FIELDS[i]) {
            return i;
        }
    }
    return -1;
}

bool parseLevel(const std::string &tok, int &value) {
    int parsed = 0;
    if (!parseIntToken(tok, parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > 5) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseMastery(const std::string &tok, int &value) {
    int parsed = 0;
    if (!parseIntToken(tok, parsed)) {
        return false;
    }
    if (parsed < 0 || parsed > 100) {
        return false;
    }
    value = parsed;
    return true;
}

Lines tokenize(const std::string &line) {
    Lines out;
    std::string cell;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!cell.empty()) {
                out.push_back(cell);
                cell.clear();
            }
            continue;
        }
        cell.push_back(ch);
    }
    if (!cell.empty()) {
        out.push_back(cell);
    }
    return out;
}
