#include "app.hpp"

#include <cctype>
#include <sstream>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    long long number = 0;
    for (size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        number = number * 10 + (token[i] - '0');
        if (number > INT_LIMIT + 1LL) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < -INT_LIMIT || number > INT_LIMIT) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_shape(const string &token) {
    return token == "SQ" || token == "LN" || token == "L" ||
           token == "T" || token == "Z";
}

string command_error(const string &code) {
    return "ERR " + code;
}
