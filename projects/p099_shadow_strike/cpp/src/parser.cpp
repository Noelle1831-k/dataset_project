#include "app.hpp"

using namespace std;

vector<string> splitLine(const string &line) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool validName(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

int parseInteger(const string &token) {
    if (token.empty()) {
        throw CommandError("SYNTAX");
    }
    errno = 0;
    char *end = nullptr;
    long value = strtol(token.c_str(), &end, 10);
    if (end == token.c_str() || *end != '\0') {
        throw CommandError("SYNTAX");
    }
    if (errno == ERANGE || value < -1000000000L || value > 1000000000L) {
        throw CommandError("RANGE");
    }
    return static_cast<int>(value);
}

int boundedInteger(const string &token, int low, int high, const string &code) {
    int value = parseInteger(token);
    if (value < low || value > high) {
        throw CommandError(code);
    }
    return value;
}

void requireCount(const vector<string> &tokens, size_t count) {
    if (tokens.empty() || tokens.size() - 1 != count) {
        throw CommandError("ARGS");
    }
}
