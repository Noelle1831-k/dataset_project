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

bool parseInteger(const string &text, long long low, long long high, long long &out) {
    if (text.empty()) { return false; }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index >= text.size()) { return false; }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') { return false; }
        if (value > 1000000000LL) { return false; }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    if (negative) { value = -value; }
    if (value < low || value > high) { return false; }
    out = value;
    return true;
}

bool validId(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_ID) { return false; }
    for (char ch : text) {
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alpha && !(ch >= '0' && ch <= '9') && ch != '_') { return false; }
    }
    return true;
}

bool validRole(const string &text) {
    return text == "TANK" || text == "HEAL" || text == "DPS" || text == "SUPPORT";
}
