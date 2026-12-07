#include "app.hpp"

using namespace std;

static bool is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_word_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return is_digit(ch) || ch == '_' || ch == '-';
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && is_blank(line[pos])) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !is_blank(line[pos])) {
            pos += 1;
        }
        parts.push_back(line.substr(start, pos - start));
    }
    return parts;
}

bool parse_int(const string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '+') {
        pos = 1;
    } else if (text[0] == '-') {
        sign = -1;
        pos = 1;
    }
    if (pos >= text.size() || text.size() - pos > 12) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (!is_digit(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
        pos += 1;
    }
    value *= sign;
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_word(const string &text, int limit, string &out) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (!is_word_char(text[i])) {
            return false;
        }
    }
    out = text;
    return true;
}

bool valid_class(const string &text) {
    return text == "interceptor" || text == "bomber" || text == "stealth";
}

bool valid_stat_field(const string &text) {
    return text == "atk" || text == "def" || text == "speed";
}

bool valid_query_field(const string &text) {
    if (text == "atk" || text == "def" || text == "speed") {
        return true;
    }
    if (text == "power" || text == "missions") {
        return true;
    }
    return text == "kills" || text == "damage";
}

bool valid_op(const string &text) {
    if (text == "lt" || text == "le" || text == "eq") {
        return true;
    }
    return text == "ge" || text == "gt" || text == "ne";
}

bool apply_op(int left, const string &op, int right, bool &out) {
    if (op == "lt") {
        out = left < right;
    } else if (op == "le") {
        out = left <= right;
    } else if (op == "eq") {
        out = left == right;
    } else if (op == "ge") {
        out = left >= right;
    } else if (op == "gt") {
        out = left > right;
    } else {
        out = left != right;
    }
    return true;
}
