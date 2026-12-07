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

string parse_integer(const string &token, long long &value) {
    if (token.empty()) {
        return "NUM";
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        return "NUM";
    }
    long long parsed = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return "NUM";
        }
        parsed = parsed * 10 + (ch - '0');
    }
    value = token[0] == '-' ? -parsed : parsed;
    return "";
}

string check_range(long long value, long long low, long long high) {
    if (value < low || value > high) {
        return "RANGE";
    }
    return "";
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_word(const string &token) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

bool valid_title(const string &token) {
    if (token.empty() || token.size() > 64) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        int code = static_cast<unsigned char>(token[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool valid_scope(const string &token) {
    return token == "OPEN" || token == "CLOSED" || token == "ALL";
}
