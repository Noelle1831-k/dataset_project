#include "app.hpp"

using namespace std;

namespace app {

string toUpper(const string &text) {
    string out = "";
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            out += static_cast<char>(ch - 32);
        } else {
            out += ch;
        }
    }
    return out;
}

vector<string> splitTokens(const string &line) {
    vector<string> tokens;
    string current = "";
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current = "";
            }
        } else {
            current += ch;
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseIntStrict(const string &token, long long *out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    long long sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        digits += 1;
        if (digits > 7) {
            return false;
        }
        index += 1;
    }
    value = value * sign;
    if (value < -1000000LL || value > 1000000LL) {
        return false;
    }
    *out = value;
    return true;
}

bool parseBounded(const string &token, int low, int high, int *out) {
    long long value = 0;
    if (!parseIntStrict(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = static_cast<int>(value);
    return true;
}

bool validId(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (upper || lower || digit) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseKind(const string &token, string *out) {
    string text = toUpper(token);
    if (text.size() != 1) {
        return false;
    }
    if (text == "S" || text == "T" || text == "C") {
        *out = text;
        return true;
    }
    return false;
}

bool parseMask(const string &token, string *out) {
    string text = toUpper(token);
    const char *names[5] = {"FULL", "RING", "DIAG", "CORNER", "HALF"};
    for (int index = 0; index < 5; index += 1) {
        if (text == names[index]) {
            *out = names[index];
            return true;
        }
    }
    return false;
}

bool parseRect(const vector<string> &tokens, size_t start,
               int width, int height, int box[4]) {
    if (tokens.size() < start + 4) {
        return false;
    }
    for (size_t offset = 0; offset < 4; offset += 1) {
        if (!parseBounded(tokens[start + offset], 0, 1000000, &box[offset])) {
            return false;
        }
    }
    if (box[0] > box[2] || box[1] > box[3]) {
        return false;
    }
    if (box[2] >= width || box[3] >= height) {
        return false;
    }
    return true;
}

}  // namespace app
