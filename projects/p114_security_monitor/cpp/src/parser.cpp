#include "app.hpp"

using namespace std;

vector<string> tokenize_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const string &token, long long low, long long high,
                   long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long number = 0;
    while (index < token.size()) {
        char current = token[index];
        if (current < '0' || current > '9') {
            return false;
        }
        int digit = current - '0';
        if (number > (LLONG_MAX - digit) / 10) {
            return false;
        }
        number = number * 10 + digit;
        index += 1;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    value = number;
    return true;
}

bool parse_ident_token(const string &token, string &value) {
    if (token.size() < 1 || token.size() > MAX_IDENT) {
        return false;
    }
    value = token;
    return true;
}

bool parse_action_token(const string &token, bool &deny) {
    if (token == "allow") {
        deny = false;
        return true;
    }
    if (token == "deny") {
        deny = true;
        return true;
    }
    return false;
}
