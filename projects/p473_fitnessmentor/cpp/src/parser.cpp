#include "app.hpp"

using namespace std;

const char *MUSCLES[5] = {"push", "pull", "legs", "core", "cardio"};
const char *EQUIPS[4] = {"none", "dumbbell", "band", "machine"};
const char *GOALS[4] = {"strength", "endurance", "weightloss", "mobility"};

vector<string> Tokenize(const string &line) {
    vector<string> out;
    string current = "";
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                out.push_back(current);
                current = "";
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    return out;
}

bool IsToken(const string &value, int limit) {
    if (value.empty() || static_cast<int>(value.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < value.size(); i += 1) {
        char ch = value[i];
        char low = ch;
        if (ch >= 'A' && ch <= 'Z') {
            low = static_cast<char>(ch - 'A' + 'a');
        }
        bool alpha = low >= 'a' && low <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool ParseInt(const string &token, int *out) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    } else if (token[0] == '+') {
        start = 1;
    }
    if (start >= token.size() || token.size() - start > 9) {
        return false;
    }
    int value = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    *out = sign * value;
    return true;
}

int ParseChoice(const string &token, const char *const *choices, int count) {
    for (int i = 0; i < count; i += 1) {
        if (token == choices[i]) {
            return i;
        }
    }
    return -1;
}

bool InRange(int value, int low, int high) {
    return value >= low && value <= high;
}

bool ParseEquipList(const string &token, unsigned *mask) {
    vector<string> parts;
    string current = "";
    for (size_t i = 0; i < token.size(); i += 1) {
        if (token[i] == ',') {
            parts.push_back(current);
            current = "";
        } else {
            current.push_back(token[i]);
        }
    }
    parts.push_back(current);
    if (parts.empty() || parts.size() > 4) {
        return false;
    }
    unsigned bits = 0;
    bool noneSeen = false;
    for (size_t i = 0; i < parts.size(); i += 1) {
        int idx = ParseChoice(parts[i], EQUIPS, 4);
        if (idx < 0) {
            return false;
        }
        if (parts[i] == "none") {
            noneSeen = true;
        }
        unsigned bit = 1u << idx;
        if ((bits & bit) != 0) {
            return false;
        }
        bits |= bit;
    }
    if (noneSeen && parts.size() > 1) {
        return false;
    }
    if (!noneSeen) {
        bits |= 1u;
    }
    *mask = bits;
    return true;
}
