#include "app.hpp"

using namespace std;

static bool isAsciiLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool isAsciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' ||
                                  line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !(line[i] == ' ' || line[i] == '\t' ||
                                    line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool validId(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > ID_MAX) {
        return false;
    }
    if (!isAsciiLetter(text[0])) {
        return false;
    }
    size_t i = 1;
    while (i < text.size()) {
        char ch = text[i];
        if (!(isAsciiLetter(ch) || isAsciiDigit(ch) || ch == '_')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool toInt(const string &text, int &out) {
    if (text.empty() || static_cast<int>(text.size()) > INT_MAX_LEN) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    size_t i = start;
    while (i < text.size()) {
        if (!isAsciiDigit(text[i])) {
            return false;
        }
        i += 1;
    }
    out = atoi(text.c_str());
    return true;
}

bool inRange(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool argcIs(const vector<string> &tokens, initializer_list<int> allowed) {
    for (int value : allowed) {
        if (static_cast<int>(tokens.size()) == value) {
            return true;
        }
    }
    return false;
}

string commandOf(const vector<string> &tokens) {
    string cmd = tokens[0];
    for (char &ch : cmd) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return cmd;
}
