#include "app.hpp"

#include <cctype>
#include <sstream>

using namespace std;

vector<string> split_tokens(const string &line) {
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
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    for (size_t cursor = index; cursor < text.size(); ++cursor) {
        if (!isdigit(static_cast<unsigned char>(text[cursor]))) {
            return false;
        }
    }
    try {
        size_t consumed = 0;
        long long parsed = stoll(text, &consumed);
        if (consumed != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

bool parse_bounded(const string &text, long long low, long long high, long long &value) {
    long long parsed = 0;
    if (!parse_int(text, parsed) || parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_kind(const string &text) {
    return text == "V" || text == "A";
}

bool valid_filter(const string &text) {
    return text == "none" || text == "blur" || text == "sepia" ||
           text == "mono" || text == "vivid";
}

long long filter_weight(const string &name) {
    if (name == "blur") {
        return 200;
    }
    if (name == "sepia") {
        return 400;
    }
    if (name == "mono") {
        return 600;
    }
    if (name == "vivid") {
        return 800;
    }
    return 0;
}

long long trunc_div(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    return numerator / denominator;
}
