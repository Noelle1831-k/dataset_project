#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(line[i]);
        if (isspace(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(line[i]);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool engine::isDecimal(const string &token) {
    if (token.empty()) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    if (token.size() > 1 && token[0] == '0') {
        return false;
    }
    return true;
}

bool engine::decodeInt(const string &token, i64 &out) {
    if (!isDecimal(token) || token.size() > 12) {
        return false;
    }
    i64 value = 0;
    for (size_t i = 0; i < token.size(); ++i) {
        value = value * 10 + (token[i] - '0');
    }
    out = value;
    return true;
}

bool engine::inRange(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

bool engine::decodeClipId(const string &token, string &out) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < token.size(); ++i) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    out = token;
    return true;
}

bool engine::decodeTag(const string &token, string &out) {
    if (token.size() < 1 || token.size() > 8) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (token[i] < 'a' || token[i] > 'z') {
            return false;
        }
    }
    out = token;
    return true;
}

string engine::decodeCommand(const string &token, bool &known) {
    string name;
    for (size_t i = 0; i < token.size(); ++i) {
        name.push_back(static_cast<char>(toupper(static_cast<unsigned char>(token[i]))));
    }
    static const char *const knownCommands[] = {"REGISTER", "REMOVE", "GRID",  "LAYER",
                                                "FILTER",   "RENDER", "ROLLBACK", "EXIT",
                                                "QUIT"};
    known = false;
    for (size_t i = 0; i < sizeof(knownCommands) / sizeof(knownCommands[0]); ++i) {
        if (name == knownCommands[i]) {
            known = true;
            break;
        }
    }
    return name;
}
