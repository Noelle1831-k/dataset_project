#include "app.hpp"

#include <climits>
#include <sstream>

using namespace std;

static const char *ID_CHARS =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

bool validId(const string &token) {
    if (token.empty() || token.size() > 20) {
        return false;
    }
    for (char ch : token) {
        if (string(ID_CHARS).find(ch) == string::npos) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long result = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (result > (LLONG_MAX - digit) / 10) {
            return false;
        }
        result = result * 10 + digit;
    }
    value = sign * result;
    return true;
}

bool exactArgs(const vector<string> &args, size_t count) {
    return args.size() == count;
}

bool parseCommand(const string &line, string &command, vector<string> &args) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        return false;
    }
    command = tokens[0];
    for (char &ch : command) {
        if (ch >= 'a' && ch <= 'z') {
            ch = ch - 'a' + 'A';
        }
    }
    args.clear();
    for (size_t index = 1; index < tokens.size(); index += 1) {
        args.push_back(tokens[index]);
    }
    return true;
}
