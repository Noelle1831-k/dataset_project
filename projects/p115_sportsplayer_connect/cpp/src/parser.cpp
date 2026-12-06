#include "app.hpp"

using namespace std;

namespace {

bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'
        || ch == '\v' || ch == '\f';
}

bool is_letter_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return false;
}

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

}  // namespace

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    string current = "";
    for (int i = 0; i < (int)line.size(); i++) {
        char ch = line[i];
        if (is_space_char(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current = "";
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool is_blank(const string &line) {
    for (int i = 0; i < (int)line.size(); i++) {
        if (!is_space_char(line[i])) {
            return false;
        }
    }
    return true;
}

bool is_comment(const string &line) {
    for (int i = 0; i < (int)line.size(); i++) {
        char ch = line[i];
        if (is_space_char(ch)) {
            continue;
        }
        return ch == '#';
    }
    return false;
}

bool parse_int(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    int pos = 0;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= (int)text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < (int)text.size()) {
        char ch = text[pos];
        if (!is_digit_char(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_CAP) {
            return false;
        }
        pos++;
    }
    out = (int)(sign * (int)value);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const string &text) {
    if (text.size() < 1 || text.size() > (size_t)ID_MAX_LEN) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (ch == '_' || is_letter_char(ch) || is_digit_char(ch)) {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_sport(const string &text) {
    if (text.size() < 1 || text.size() > (size_t)SPORT_MAX_LEN) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i++) {
        if (!is_letter_char(text[i])) {
            return false;
        }
    }
    return true;
}

string normalize_sport(const string &text) {
    string result = "";
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        result.push_back(ch);
    }
    return result;
}
