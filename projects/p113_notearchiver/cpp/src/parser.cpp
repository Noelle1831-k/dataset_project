#include "app.hpp"
using namespace std;

static bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpace(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isSpace(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseUint(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    long long number = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > MAX_ID) {
            return false;
        }
    }
    value = static_cast<int>(number);
    return true;
}

bool parseId(const string &text, int &value) {
    if (!parseUint(text, value)) {
        return false;
    }
    return value > 0;
}

bool validName(const string &text) {
    if (text.empty() || text.size() > static_cast<size_t>(NAME_LIMIT)) {
        return false;
    }
    for (char ch : text) {
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool scoreInRange(int value) {
    return value >= 0 && value <= MAX_SCORE;
}
