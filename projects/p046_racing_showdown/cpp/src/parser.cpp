#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> out;
    string buf;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!buf.empty()) {
                out.push_back(buf);
                buf.clear();
            }
        } else {
            buf.push_back(ch);
        }
    }
    if (!buf.empty()) {
        out.push_back(buf);
    }
    return out;
}

bool parse_int(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 100000000000000000LL) {
            value = 100000000000000000LL;
            continue;
        }
        value = value * 10 + (ch - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool valid_id(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_class(const string &text) {
    if (text == "stock" || text == "rally" || text == "formula") {
        return true;
    }
    return false;
}

bool valid_feat(const string &text) {
    if (text == "nitro" || text == "drift" || text == "slipstream") {
        return true;
    }
    return false;
}

bool in_range(long long value, long long low, long long high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}

Outcome error_outcome(const string &code) {
    Outcome outcome;
    outcome.text = "ERR " + code;
    outcome.hasRecord = false;
    outcome.record.action = "";
    outcome.record.prev = 0;
    outcome.record.power = 0;
    outcome.record.grip = 0;
    outcome.record.slots = 0;
    return outcome;
}
