#include "app.hpp"

using namespace std;

const char *ROLE_NAMES[ROLE_COUNT] = {"TANK", "HEALER", "DPS", "CASTER", "SUPPORT"};

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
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

ParseInt parseInteger(const string &token) {
    ParseInt out;
    out.ok = false;
    out.value = 0;
    if (token.empty()) {
        return out;
    }
    int sign = 1;
    size_t start = 0;
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    } else if (token[0] == '+') {
        start = 1;
    }
    if (start >= token.size()) {
        return out;
    }
    int value = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return out;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return out;
        }
    }
    out.ok = true;
    out.value = sign * value;
    return out;
}

bool validId(const string &token) {
    if (token.size() < 1 || (int)token.size() > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validName(const string &token) {
    if (token.size() < 1 || (int)token.size() > NAME_LIMIT) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        int code = (int)token[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool validRole(const string &token) {
    for (int i = 0; i < ROLE_COUNT; i += 1) {
        if (token == ROLE_NAMES[i]) {
            return true;
        }
    }
    return false;
}

int roleIndex(const string &token) {
    for (int i = 0; i < ROLE_COUNT; i += 1) {
        if (token == ROLE_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

bool validMetric(const string &token) {
    if (token == "atk" || token == "defn") {
        return true;
    }
    return token == "util" || token == "total";
}

bool validField(const string &token) {
    if (token == "atk" || token == "defn") {
        return true;
    }
    return token == "util" || token == "role" || token == "name";
}

bool statOk(int value) {
    if (value < STAT_MIN || value > STAT_MAX) {
        return false;
    }
    return true;
}
