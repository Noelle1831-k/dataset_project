#include "app.hpp"

using namespace std;

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

string upper_copy(const string &text) {
    string out;
    out.reserve(text.size());
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            out.push_back((char)(ch - 'a' + 'A'));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

vector<string> tokenize(const string &line) {
    vector<string> toks;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !is_space_char(line[index])) {
            index += 1;
        }
        toks.push_back(line.substr(start, index - start));
    }
    return toks;
}

bool parse_integer(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        start = 1;
    }
    if (start >= tok.size() || (int)(tok.size() - start) > MAX_DIGITS) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        if (!is_digit_char(tok[i])) {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool parse_identifier(const string &tok, string &out) {
    if (tok.empty() || (int)tok.size() > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = is_digit_char(ch) || (ch >= 'a' && ch <= 'z') ||
                  (ch >= 'A' && ch <= 'Z') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    out = upper_copy(tok);
    return true;
}

bool parse_rule(const string &tok, const vector<string> &allowed, string &out) {
    string probe = upper_copy(tok);
    for (size_t i = 0; i < allowed.size(); i += 1) {
        if (probe == allowed[i]) {
            out = allowed[i];
            return true;
        }
    }
    return false;
}

vector<string> rule_names(const char *const *items, int count) {
    vector<string> names;
    for (int i = 0; i < count; i += 1) {
        names.push_back(items[i]);
    }
    return names;
}
