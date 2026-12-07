#include "app.hpp"

#include <sstream>

using namespace std;

bool isRole(const string &tok) {
    return tok == "FWD" || tok == "MID" || tok == "DEF" || tok == "GK";
}

bool isName(const string &tok) {
    if (tok.size() < 1 || tok.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < tok.size(); index += 1) {
        char ch = tok[index];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
    }
    return true;
}

int clampInt(int value, int lo, int hi) {
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string tok;
    while (stream >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

bool parseBounded(const string &tok, int lo, int hi, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        return false;
    }
    if (tok[0] == '+') {
        start = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    size_t digits = tok.size() - start;
    if (digits < 1 || digits > 9) {
        return false;
    }
    for (size_t index = start; index < tok.size(); index += 1) {
        if (tok[index] < '0' || tok[index] > '9') {
            return false;
        }
    }
    int value = atoi(tok.substr(start).c_str());
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}
