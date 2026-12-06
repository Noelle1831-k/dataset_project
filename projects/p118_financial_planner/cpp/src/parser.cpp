#include "app.hpp"
using namespace std;

namespace planner {
vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string token;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseLong(const string &text, long long low, long long high, long long &value) {
    if (text.empty() || text[0] == '-') {
        return false;
    }
    if (text.size() > 1 && text[0] == '0') {
        return false;
    }
    long long current = 0;
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (current > (high - digit) / 10) {
            return false;
        }
        current = current * 10 + digit;
    }
    if (current < low) {
        return false;
    }
    value = current;
    return true;
}

bool validCategory(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_CATEGORY) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!(std::isalnum(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validKind(const string &text) {
    return text == "IN" || text == "EX";
}
}
