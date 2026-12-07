#include "app.hpp"

using namespace std;

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'
        || ch == '\f' || ch == '\v';
}

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpaceChar(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isSpaceChar(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool isWord(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(upper || lower || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

ParseResult parseInteger(const string &token, long long low, long long high) {
    ParseResult result{0, "ERR_INT"};
    if (token.empty()) {
        return result;
    }
    size_t start = 0;
    long long sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        start = 1;
    }
    if (start == token.size()) {
        return result;
    }
    if (token.size() - start > 15) {
        result.err = "ERR_RANGE";
        return result;
    }
    long long value = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return result;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        result.err = "ERR_RANGE";
        return result;
    }
    result.value = value;
    result.err = "";
    return result;
}

string asError(const string &code) {
    if (code.rfind("ERR ", 0) == 0) {
        return code;
    }
    if (code.rfind("ERR_", 0) == 0) {
        return "ERR " + code.substr(4);
    }
    return code;
}
