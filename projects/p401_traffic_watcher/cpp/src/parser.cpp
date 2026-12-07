#include "app.hpp"

#include <cerrno>
#include <climits>
#include <sstream>

using namespace std;

vector<string> split_tokens(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) {
        return false;
    }
    for (size_t i = start; i < token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(token.c_str(), &end, 10);
    if (end == NULL || *end != '\0' || errno == ERANGE) {
        return false;
    }
    if (value > INT_MAX) {
        out = INT_MAX;
    } else if (value < INT_MIN) {
        out = INT_MIN;
    } else {
        out = static_cast<int>(value);
    }
    return true;
}

bool parse_field(const string &token, int low, int high, int &out,
                 string &error) {
    int value = 0;
    if (!parse_integer(token, value)) {
        error = "ERR SYNTAX";
        return false;
    }
    if (value < low || value > high) {
        error = "ERR RANGE";
        return false;
    }
    out = value;
    error.clear();
    return true;
}

bool valid_id(const string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool good = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        good = good || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!good) {
            return false;
        }
    }
    return true;
}

bool valid_name(const string &token) {
    if (token.size() < 1 || token.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool good = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        good = good || (ch >= '0' && ch <= '9');
        good = good || ch == '_' || ch == '-' || ch == '.';
        if (!good) {
            return false;
        }
    }
    return true;
}

bool valid_status(const string &token) {
    return token == "FREE" || token == "MODERATE"
        || token == "HEAVY" || token == "SEVERE";
}
