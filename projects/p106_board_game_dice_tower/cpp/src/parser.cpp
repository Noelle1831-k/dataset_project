#include "app.hpp"

using namespace std;

string trimText(const string &text) {
    int begin = 0;
    int end = static_cast<int>(text.size());
    while (begin < end) {
        char ch = text[begin];
        if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r') {
            break;
        }
        begin += 1;
    }
    while (end > begin) {
        char ch = text[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r') {
            break;
        }
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

vector<string> tokenize(const string &line) {
    string text = trimText(line);
    vector<string> tokens;
    string current;
    for (size_t i = 0; i <= text.size(); i += 1) {
        if (i == text.size() || text[i] == ' ') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(text[i]);
        }
    }
    return tokens;
}

bool parseInteger(const string &token, long long &value) {
    string text = trimText(token);
    if (text.empty()) {
        return false;
    }
    long long sign = 1;
    size_t index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long acc = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2000000000LL) {
            return false;
        }
        index += 1;
    }
    value = sign * acc;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool parseArgs(const vector<string> &tokens, int wanted, vector<long long> &values) {
    if (static_cast<int>(tokens.size()) != wanted + 1) {
        return false;
    }
    values.clear();
    for (size_t i = 1; i < tokens.size(); i += 1) {
        long long number = 0;
        if (!parseInteger(tokens[i], number)) {
            return false;
        }
        values.push_back(number);
    }
    return true;
}

string configError(long long sides, long long dice, long long levels) {
    if (!inRange(sides, MIN_SIDES, MAX_SIDES)) {
        return "BAD_RANGE";
    }
    if (!inRange(dice, 1, MAX_DICE)) {
        return "BAD_RANGE";
    }
    if (!inRange(levels, 0, MAX_LEVELS)) {
        return "BAD_RANGE";
    }
    return "";
}
