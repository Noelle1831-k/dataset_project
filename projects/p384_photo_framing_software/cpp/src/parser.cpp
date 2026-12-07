#include "app.hpp"

using namespace std;

bool parse_int(const string &text, int &value) {
    value = 0;
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long acc = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        acc = acc * 10 + (text[i] - '0');
        if (acc > 1000000000LL) {
            return false;
        }
    }
    if (text[0] == '-') {
        acc = -acc;
    }
    value = (int)acc;
    return acc >= -1000000000LL;
}

bool parse_uint(const string &text, int &value) {
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool is_name(const string &text, int limit) {
    if (text.empty() || (int)text.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < 'a' || text[i] > 'z') {
            return false;
        }
    }
    return true;
}

bool in_set(const string &text, const vector<string> &allowed) {
    for (size_t i = 0; i < allowed.size(); i += 1) {
        if (allowed[i] == text) {
            return true;
        }
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            if (!cur.empty()) {
                tokens.push_back(cur);
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        tokens.push_back(cur);
    }
    return tokens;
}

bool valid_style(const string &text) {
    static const vector<string> styles = {"artistic", "classic", "modern"};
    return in_set(text, styles);
}

bool valid_effect(const string &text) {
    static const vector<string> effects = {"glow", "none", "shadow", "vignette"};
    return in_set(text, effects);
}

bool valid_sort(const string &text) {
    static const vector<string> sorts = {"area", "border", "id", "x", "y"};
    return in_set(text, sorts);
}
