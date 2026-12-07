#include "app.hpp"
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

bool parse_int(const string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long result = 0;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (result > 100000000000000LL) {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > 1000000000000000LL) {
            return false;
        }
    }
    value = sign * result;
    return true;
}

bool is_identifier(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_status(const string &text) {
    return text == "unexplored" || text == "cleared" || text == "failed";
}

const char *status_name(int status) {
    if (status == STATUS_CLEARED) {
        return "cleared";
    }
    if (status == STATUS_FAILED) {
        return "failed";
    }
    return "unexplored";
}
