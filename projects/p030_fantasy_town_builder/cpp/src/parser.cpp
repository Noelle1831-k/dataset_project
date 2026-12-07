#include "app.hpp"
#include <cctype>
#include <sstream>
using namespace std;

namespace parser {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    stringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const string &text, int low, int high, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    bool negative = false;
    if (text[pos] == '-') {
        negative = true;
        pos += 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long total = 0;
    for (size_t index = pos; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
    }
    if (negative) {
        total = -total;
    }
    if (total < low || total > high) {
        return false;
    }
    value = static_cast<int>(total);
    return true;
}

string commandKey(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string key = tokens[0];
    for (size_t index = 0; index < key.size(); ++index) {
        key[index] = static_cast<char>(toupper(key[index]));
    }
    return key;
}

}  // namespace parser
