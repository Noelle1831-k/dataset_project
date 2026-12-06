#include "app.hpp"

using namespace std;

namespace parser {

string trim(const string &line) {
    int begin = 0;
    int end = static_cast<int>(line.size());
    while (begin < end && (line[begin] == ' ' || line[begin] == '\t' ||
                           line[begin] == '\r' || line[begin] == '\n')) {
        begin += 1;
    }
    while (end > begin && (line[end - 1] == ' ' || line[end - 1] == '\t' ||
                           line[end - 1] == '\r' || line[end - 1] == '\n')) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    int index = 0;
    int length = static_cast<int>(line.size());
    while (index < length) {
        while (index < length && (line[index] == ' ' || line[index] == '\t' ||
                                  line[index] == '\r' || line[index] == '\n')) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int start = index;
        while (index < length && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool toInt(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    int start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start == static_cast<int>(token.size())) {
        return false;
    }
    long long parsed = 0;
    for (int index = start; index < static_cast<int>(token.size()); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > INT_LIMIT) {
            return false;
        }
    }
    value = static_cast<int>(negative ? -parsed : parsed);
    return true;
}

bool inRange(int value, int low, int high) {
    return value >= low && value <= high;
}

bool isIdCharacter(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

bool validId(const string &token) {
    if (token.empty() || token.size() > 20) {
        return false;
    }
    for (char ch : token) {
        if (!isIdCharacter(ch)) {
            return false;
        }
    }
    return true;
}

bool validCategory(const string &token) {
    return validId(token) && token.size() <= 16;
}

}
