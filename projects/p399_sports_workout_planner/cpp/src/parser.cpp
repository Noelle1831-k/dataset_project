#include "app.hpp"

using namespace std;

const vector<string> SPORTS = {"RUN", "CYCLE", "STRENGTH", "SWIM", "HIIT"};
const vector<string> GOALS = {"CUT", "BULK", "ENDURANCE", "RECOVERY"};
const vector<string> TYPES = {"STRENGTH", "CARDIO", "MOBILITY"};

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
        index += 1;
    }
    while (index < line.size()) {
        size_t start = index;
        while (index < line.size() &&
               !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
    }
    return tokens;
}

bool parseInteger(const string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        index += 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long value = 0;
    bool any = false;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value < 1000000000LL) {
            value = value * 10 + (ch - '0');
        }
        any = true;
        index += 1;
    }
    if (!any) {
        return false;
    }
    out = negative ? -value : value;
    return true;
}

bool inRange(const string &token, int low, int high, int &out) {
    long long value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseId(const string &token, string &out) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = token;
    return true;
}

bool parseChoice(const string &token, const vector<string> &choices, string &out) {
    for (size_t index = 0; index < choices.size(); index += 1) {
        if (choices[index] == token) {
            out = token;
            return true;
        }
    }
    return false;
}

QuerySpec parseQueryMode(const vector<string> &tokens) {
    QuerySpec spec;
    if (tokens.size() < 2) {
        spec.error = "SYNTAX";
        return spec;
    }
    spec.mode = tokens[1];
    if (spec.mode == "LIST") {
        if (tokens.size() == 3) {
            string kind;
            if (!parseChoice(tokens[2], TYPES, kind)) {
                spec.error = "BAD_TYPE";
                return spec;
            }
            spec.hasType = true;
            spec.type = kind;
            return spec;
        }
        if (tokens.size() != 2) {
            spec.error = "SYNTAX";
        }
        return spec;
    }
    if (spec.mode == "TOP") {
        if (tokens.size() != 3) {
            spec.error = "SYNTAX";
        }
        return spec;
    }
    if (spec.mode == "STATS" || spec.mode == "TIPS") {
        if (tokens.size() != 2) {
            spec.error = "SYNTAX";
        }
        return spec;
    }
    spec.error = "BAD_QUERY";
    return spec;
}
