#include "app.hpp"

using namespace std;

vector<string> split_line(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool is_blank(const string &line) {
    for (size_t i = 0; i < line.size(); i += 1) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t i = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        i = 1;
    } else if (token[0] == '+') {
        i = 1;
    }
    if (i >= token.size()) {
        return false;
    }
    long long value = 0;
    while (i < token.size()) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        i += 1;
    }
    out = (int)(sign * (int)value);
    return true;
}

bool parse_bounded(const string &token, int low, int high, int &out, string &err) {
    int value = 0;
    if (!parse_int(token, value)) {
        err = "ERR TYPE";
        return false;
    }
    if (value < low || value > high) {
        err = "ERR RANGE";
        return false;
    }
    out = value;
    err = "";
    return true;
}

bool valid_name(const string &token) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = (ch >= '0' && ch <= '9');
        if (letter || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_class(const string &token) {
    return token == "local" || token == "arterial" || token == "highway" || token == "express";
}

int arity_of(const string &word) {
    if (word == "ADD") {
        return 5;
    }
    if (word == "OBS") {
        return 5;
    }
    if (word == "DEL") {
        return 1;
    }
    if (word == "PREDICT") {
        return 2;
    }
    if (word == "RANK") {
        return 1;
    }
    if (word == "QUERY") {
        return 3;
    }
    if (word == "STATS") {
        return 1;
    }
    if (word == "UNDO") {
        return 0;
    }
    return -1;
}

bool known_command(const string &word) {
    return arity_of(word) >= 0;
}
