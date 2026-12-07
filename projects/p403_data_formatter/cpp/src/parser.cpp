#include "app.hpp"

#include <sstream>

using namespace std;

void splitLine(const string &line, string &command, vector<string> &args) {
    args.clear();
    command.clear();
    istringstream input(line);
    string token;
    if (!(input >> token)) {
        return;
    }
    command = token;
    for (char &ch : command) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    while (input >> token) {
        args.push_back(token);
    }
}

bool parseInteger(const string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index == text.size()) {
        return false;
    }
    long long magnitude = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        index += 1;
    }
    value = sign * magnitude;
    return true;
}

bool isWord(const string &text) {
    if (text.size() < 1 || text.size() > 20) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

static bool rangeValue(const string &text, int low, int high, int &value) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseId(const string &text, int &value) {
    return rangeValue(text, 1, 1000000, value);
}

bool parseScore(const string &text, int &value) {
    return rangeValue(text, 0, 1000, value);
}

bool parseActive(const string &text, int &value) {
    return rangeValue(text, 0, 1, value);
}

bool parsePct(const string &text, int &value) {
    return rangeValue(text, 0, 200, value);
}
