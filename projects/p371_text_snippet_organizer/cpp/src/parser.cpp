#include "app.hpp"

#include <cctype>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (isspace(static_cast<unsigned char>(ch))) {
            if (cur.size() > 0) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (cur.size() > 0) {
        out.push_back(cur);
    }
    return out;
}

bool parse_int(const string &text, int &out) {
    if (text.size() == 0 || text.size() > 9) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    for (size_t i = start; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i++) {
        value = value * 10 + (text[i] - '0');
    }
    if (text[0] == '-' && start == 1) {
        value = -value;
    }
    if (value > INT_LIMIT || value < -INT_LIMIT) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool check_name(const string &text, int max_len) {
    if (text.size() == 0 || static_cast<int>(text.size()) > max_len) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_id(const string &text) {
    return check_name(text, MAX_ID_LEN);
}

bool valid_tag(const string &text) {
    return check_name(text, MAX_TAG_LEN);
}

bool valid_lang(const string &text) {
    if (text.size() < 2 || static_cast<int>(text.size()) > MAX_LANG_LEN) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

bool valid_text(const string &text, int max_len) {
    if (text.size() == 0 || static_cast<int>(text.size()) > max_len) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++) {
        int code = static_cast<int>(text[i]);
        if (code < 32 || code > 126) {
            return false;
        }
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
