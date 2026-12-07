#include "app.hpp"

using namespace std;

static bool is_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parse_int(const string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        i = 1;
    }
    if (i == token.size()) {
        return false;
    }
    long long value = 0;
    for (; i < token.size(); i += 1) {
        char ch = token[i];
        if (!is_digit(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool valid_track_id(const string &tid) {
    if (tid.size() < 1 || tid.size() > 16) {
        return false;
    }
    if (!is_letter(tid[0])) {
        return false;
    }
    for (size_t i = 1; i < tid.size(); i += 1) {
        char ch = tid[i];
        if (!is_letter(ch) && !is_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_bpm(const string &token, long long low, long long high, int &out) {
    long long value = 0;
    if (!parse_int(token, value) || value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_ms(const string &token, long long &out) {
    long long value = 0;
    if (!parse_int(token, value) || value < 0) {
        return false;
    }
    out = value;
    return true;
}

bool parse_k(const string &token, int &out) {
    long long value = 0;
    if (!parse_int(token, value) || value < 1 || value > 1000) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

string command_of(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string head = tokens[0];
    for (size_t i = 0; i < head.size(); i += 1) {
        head[i] = static_cast<char>(toupper(static_cast<unsigned char>(head[i])));
    }
    for (size_t i = 0; i < head.size(); i += 1) {
        if (!is_letter(head[i])) {
            return "";
        }
    }
    return head;
}
