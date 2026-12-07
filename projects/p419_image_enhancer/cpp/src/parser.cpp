#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && (line[index] == ' ' || line[index] == '\t' ||
                                       line[index] == '\r' || line[index] == '\n')) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseIntStrict(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    if (token[0] == '+' || token[0] == '-') {
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    for (size_t pos = index; pos < token.size(); pos += 1) {
        if (token[pos] < '0' || token[pos] > '9') {
            return false;
        }
    }
    long long number = 0;
    for (size_t pos = index; pos < token.size(); pos += 1) {
        number = number * 10 + (token[pos] - '0');
    }
    value = token[0] == '-' ? -number : number;
    return true;
}

bool parseArgs(const vector<string> &tokens, size_t start, size_t count,
               vector<long long> &out) {
    if (tokens.size() != start + count) {
        return false;
    }
    out.clear();
    for (size_t index = start; index < tokens.size(); index += 1) {
        long long value = 0;
        if (!parseIntStrict(tokens[index], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool validId(const string &value) {
    if (value.empty() || value.size() > static_cast<size_t>(MAX_ID_LEN) || value == "ALL") {
        return false;
    }
    for (size_t index = 0; index < value.size(); index += 1) {
        char ch = value[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
