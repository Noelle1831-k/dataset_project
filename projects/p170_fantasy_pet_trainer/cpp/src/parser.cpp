#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;

vector<string> tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseId(const string &token, string &value) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    value = token;
    return true;
}

bool parseInteger(const string &token, int low, int high, int &value) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) {
        return false;
    }
    long long number = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
    }
    if (start == 1) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool parseSpecies(const string &token, bool allowAll, string &value) {
    if (allowAll && token == "all") {
        value = "all";
        return true;
    }
    if (token == "dragon" || token == "unicorn" || token == "phoenix") {
        value = token;
        return true;
    }
    return false;
}

bool parseSkill(const string &token, string &value) {
    if (token == "fly" || token == "race" || token == "battle") {
        value = token;
        return true;
    }
    return false;
}

string commandName(const string &token) {
    string upper = token;
    for (size_t i = 0; i < upper.size(); i += 1) {
        upper[i] = static_cast<char>(toupper(upper[i]));
    }
    return upper;
}
