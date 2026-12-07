#include "app.hpp"

#include <cctype>
#include <string>
#include <vector>

using namespace std;

namespace app {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current = "";
    for (size_t i = 0; i < line.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(line[i]);
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current = "";
            }
            continue;
        }
        current.push_back(line[i]);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseUint(const string &text, long long &out) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
    }
    out = value;
    return true;
}

bool parseIntRange(const string &text, long long low, long long high, long long &out) {
    long long value = 0;
    if (!parseUint(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parseClass(const string &text, string &out) {
    if (text == "STD" || text == "SUP" || text == "DLX") {
        out = text;
        return true;
    }
    return false;
}

bool parseName(const string &text, string &out) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (digit || lower || upper || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    out = text;
    return true;
}

string nextRoomId(size_t roomCount) {
    return "R" + to_string(roomCount + 1);
}

}  // namespace app
