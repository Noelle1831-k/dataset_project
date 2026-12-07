#include "app.hpp"

using namespace std;

ParseError::ParseError(const string &value) {
    code = value;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

int parse_int(const string &text, int low, int high) {
    if (text.empty()) {
        throw ParseError("BAD_ARGS");
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '+') {
        start = 1;
    } else if (text[0] == '-') {
        start = 1;
        sign = -1;
    }
    if (start == text.size()) {
        throw ParseError("BAD_ARGS");
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            throw ParseError("BAD_ARGS");
        }
        value = value * 10 + (text[i] - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        throw ParseError("RANGE");
    }
    return static_cast<int>(value);
}

string parse_id(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        throw ParseError("BAD_ID");
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            throw ParseError("BAD_ID");
        }
    }
    return text;
}

int parse_flag(const string &text) {
    if (text == "0") {
        return 0;
    }
    if (text == "1") {
        return 1;
    }
    throw ParseError("BAD_FLAG");
}

vector<string> parse_claim_list(const string &text,
    const map<string, Mission> &known) {
    vector<string> claims;
    if (text == "-") {
        return claims;
    }
    map<string, bool> seen;
    size_t start = 0;
    while (start <= text.size()) {
        size_t comma = text.find(',', start);
        string part;
        if (comma == string::npos) {
            part = text.substr(start);
        } else {
            part = text.substr(start, comma - start);
        }
        string mid = parse_id(part);
        if (seen.find(mid) != seen.end()) {
            throw ParseError("DUP_CLAIM");
        }
        if (known.find(mid) == known.end()) {
            throw ParseError("UNKNOWN_MISSION");
        }
        seen[mid] = true;
        claims.push_back(mid);
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    return claims;
}

void need_count(const vector<string> &tokens, int count) {
    if (static_cast<int>(tokens.size()) != count) {
        throw ParseError("BAD_ARGS");
    }
}
