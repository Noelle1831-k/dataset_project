#include "app.hpp"

#include <cctype>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        size_t start = i;
        while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool parseInteger(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t i = 0;
    if (text[0] == '+' || text[0] == '-') {
        i = 1;
    }
    if (i >= text.size()) {
        return false;
    }
    size_t digits = i;
    while (i < text.size() && isdigit(static_cast<unsigned char>(text[i]))) {
        i += 1;
    }
    if (i != text.size() || i == digits) {
        return false;
    }
    long long value = 0;
    for (size_t j = digits; j < text.size(); j += 1) {
        value = value * 10 + (text[j] - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

string upperText(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

int indexIn(const char *const *names, int count, const string &token) {
    string name = upperText(token);
    for (int i = 0; i < count; i += 1) {
        if (name == names[i]) {
            return i;
        }
    }
    return -1;
}

bool validName(const char *const *names, int count, const string &token) {
    return indexIn(names, count, token) >= 0;
}
