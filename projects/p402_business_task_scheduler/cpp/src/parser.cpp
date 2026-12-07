#include "app.hpp"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

vector<string> split_line(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space_char(line[index])) {
            index++;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !is_space_char(line[index])) {
            index++;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const string &text, int &out) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits++;
        index++;
    }
    if (digits == 0) {
        return false;
    }
    value = value * sign;
    if (value < -1000000LL || value > 1000000000LL) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parse_domain(const string &text, int low, int high, int &out, string &error) {
    int value = 0;
    if (!parse_int(text, value)) {
        error = "ERR SYNTAX";
        return false;
    }
    if (value < low || value > high) {
        error = "ERR RANGE";
        return false;
    }
    out = value;
    error = "";
    return true;
}

bool is_word(const string &text, int limit) {
    if (text.empty() || (int)text.size() > limit) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index++) {
        int code = (int)text[index];
        bool alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
        bool digit = code >= 48 && code <= 57;
        if (alpha || digit || text[index] == '_' || text[index] == '-') {
            continue;
        }
        return false;
    }
    return true;
}

string upper_word(const string &text) {
    string word = text;
    for (size_t index = 0; index < word.size(); index++) {
        word[index] = (char)toupper((unsigned char)word[index]);
    }
    return word;
}

string parse_status(const string &text) {
    string word = upper_word(text);
    if (word == "ALL" || word == "OPEN" || word == "ACTIVE" || word == "DONE") {
        return word;
    }
    return "";
}
