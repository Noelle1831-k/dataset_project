#include "app.hpp"

using namespace std;

static const char *kKinds[] = {"landmark", "museum", "festival", "event"};
static const char *kIdChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
static const char *kCountryChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-";

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string current;
    for (size_t i = 0; i <= line.size(); ++i) {
        char ch = (i < line.size()) ? line[i] : ' ';
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    return parts;
}

bool parse_int(const string &token, int low, int high, int &out) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
    }
    if (value < low) {
        return false;
    }
    out = (int)value;
    return true;
}

static bool allowed_chars(const string &token, const char *allowed) {
    for (size_t i = 0; i < token.size(); ++i) {
        if (strchr(allowed, token[i]) == nullptr) {
            return false;
        }
    }
    return true;
}

bool valid_id(const string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    return allowed_chars(token, kIdChars);
}

bool valid_country(const string &token) {
    if (token.size() < 1 || token.size() > 12) {
        return false;
    }
    return allowed_chars(token, kCountryChars);
}

bool valid_kind(const string &token) {
    for (size_t i = 0; i < 4; ++i) {
        if (token == kKinds[i]) {
            return true;
        }
    }
    return false;
}
