#include "app.hpp"

using namespace std;

static bool isNameStart(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch == '_';
}

static bool isNamePart(char ch) {
    if (isNameStart(ch)) {
        return true;
    }
    return ch >= '0' && ch <= '9';
}

static bool isTagStart(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool isTagPart(char ch) {
    if (isTagStart(ch)) {
        return true;
    }
    return (ch >= '0' && ch <= '9') || ch == '_';
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const string &text, long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start >= text.size()) {
        return false;
    }
    int digits = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        digits += 1;
    }
    if (digits > 10) {
        return false;
    }
    long parsed = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        parsed = parsed * 10 + (text[i] - '0');
    }
    if (start == 1) {
        parsed = -parsed;
    }
    if (parsed < -INT_LIMIT || parsed > INT_LIMIT) {
        return false;
    }
    value = parsed;
    return true;
}

bool validName(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    if (!isNameStart(text[0])) {
        return false;
    }
    for (size_t i = 1; i < text.size(); i += 1) {
        if (!isNamePart(text[i])) {
            return false;
        }
    }
    return true;
}

bool validTag(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    if (!isTagStart(text[0])) {
        return false;
    }
    for (size_t i = 1; i < text.size(); i += 1) {
        if (!isTagPart(text[i])) {
            return false;
        }
    }
    return true;
}

int roleIndex(const string &text) {
    string upper;
    for (size_t i = 0; i < text.size(); i += 1) {
        upper.push_back((char)toupper((unsigned char)text[i]));
    }
    for (int i = 0; i < 4; i += 1) {
        if (upper == ROLES[i]) {
            return i;
        }
    }
    return -1;
}

bool inRange(long value, long low, long high) {
    return value >= low && value <= high;
}
