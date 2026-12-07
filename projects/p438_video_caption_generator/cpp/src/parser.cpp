/* Line tokenizer plus integer, identifier and caption-text validation. */

#include "app.hpp"

vector<string> tokenize(const string &line) {
    istringstream splitter(line);
    vector<string> tokens;
    string token;
    while (splitter >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (; pos < tok.size(); pos += 1) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    out = sign * value;
    return true;
}

bool parse_ranged(const string &tok, long long lo, long long hi, long long &out) {
    long long value = 0;
    if (!parse_int(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool valid_id(const string &tok) {
    if (tok.empty() || tok.size() > static_cast<size_t>(ID_MAX)) {
        return false;
    }
    char first = tok[0];
    bool first_ok = (first >= 'A' && first <= 'Z') ||
                    (first >= 'a' && first <= 'z') ||
                    (first >= '0' && first <= '9');
    if (!first_ok) {
        return false;
    }
    for (size_t i = 1; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool tail_ok = (ch >= 'A' && ch <= 'Z') ||
                       (ch >= 'a' && ch <= 'z') ||
                       (ch >= '0' && ch <= '9') || ch == '_';
        if (!tail_ok) {
            return false;
        }
    }
    return true;
}

bool valid_lang(const string &tok) {
    if (tok.size() < static_cast<size_t>(LANG_MIN) ||
        tok.size() > static_cast<size_t>(LANG_MAX)) {
        return false;
    }
    for (char ch : tok) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

bool valid_word(const string &tok) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    for (char ch : tok) {
        bool word_ok = (ch >= 'A' && ch <= 'Z') ||
                       (ch >= 'a' && ch <= 'z') ||
                       (ch >= '0' && ch <= '9') || ch == '\'';
        if (!word_ok) {
            return false;
        }
    }
    return true;
}

bool parse_words(const vector<string> &tokens, int from, string &out) {
    if (from < 0 || from >= static_cast<int>(tokens.size())) {
        return false;
    }
    int count = static_cast<int>(tokens.size()) - from;
    if (count > WORD_MAX) {
        return false;
    }
    string text;
    long long chars = 0;
    for (int i = from; i < static_cast<int>(tokens.size()); i += 1) {
        if (!valid_word(tokens[i])) {
            return false;
        }
        if (!text.empty()) {
            text += " ";
            chars += 1;
        }
        text += tokens[i];
        chars += static_cast<long long>(tokens[i].size());
    }
    if (chars > TEXT_MAX) {
        return false;
    }
    out = text;
    return true;
}

bool parse_selector(const string &tok, string &out) {
    if (tok == "*") {
        out = "*";
        return true;
    }
    if (valid_lang(tok)) {
        out = tok;
        return true;
    }
    return false;
}
