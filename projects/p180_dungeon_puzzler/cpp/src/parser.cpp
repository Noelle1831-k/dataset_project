#include "app.hpp"

static const char *const KINDS[4] = {"LOGIC", "RIDDLE", "TRAP", "MAZE"};

vector<string> tokens(const string &line) {
    vector<string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        string part;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            part.push_back(line[i]);
            i += 1;
        }
        out.push_back(part);
    }
    return out;
}

bool to_int(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long acc = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        acc = acc * 10 + (text[i] - '0');
        if (acc > 1000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(acc) * sign;
    return true;
}

bool to_int_range(const string &text, int low, int high, int &value) {
    int parsed = 0;
    if (!to_int(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool is_kind(const string &text) {
    for (int i = 0; i < 4; i += 1) {
        if (text == KINDS[i]) {
            return true;
        }
    }
    return false;
}

bool parse_room(const string &text, int rooms, int &value) {
    return to_int_range(text, 1, rooms, value);
}

bool arity(const vector<string> &tok, size_t expected) {
    return tok.size() == expected;
}
