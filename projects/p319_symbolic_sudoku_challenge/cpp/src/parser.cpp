#include "app.hpp"

#include <cctype>

using namespace std;

bool parse_integer(const string &token, int &out) {
    string text = token;
    while (!text.empty() && isspace(static_cast<unsigned char>(text.front()))) {
        text.erase(text.begin());
    }
    while (!text.empty() && isspace(static_cast<unsigned char>(text.back()))) {
        text.pop_back();
    }
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483647LL) {
            return false;
        }
    }
    out = static_cast<int>(sign * value);
    return true;
}

bool parse_bounded(const string &token, int low, int high, int &out) {
    int value = 0;
    if (!parse_integer(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parse_coord(const string &token, int &out) {
    return parse_bounded(token, 1, 9, out);
}

bool parse_symbol(const string &token, int &out) {
    return parse_bounded(token, 1, 9, out);
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

string command_name(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(toupper(static_cast<unsigned char>(command[i])));
    }
    return command;
}
