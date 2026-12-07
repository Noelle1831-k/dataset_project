#include "app.hpp"

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

void tokenize(const string &line, vector<string> &out) {
    out.clear();
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t begin = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        out.push_back(line.substr(begin, i - begin));
    }
}

bool parse_int(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= tok.size() || tok.size() - pos > 12) {
        return false;
    }
    long long value = 0;
    for (size_t i = pos; i < tok.size(); i += 1) {
        if (!is_digit(tok[i])) {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool parse_index(const string &tok, int &out) {
    long long value = 0;
    if (!parse_int(tok, value)) {
        return false;
    }
    if (value < 0 || value > 255) {
        return false;
    }
    out = (int)value;
    return true;
}

bool valid_id(const string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || is_digit(ch) || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool valid_lang(const string &tok) {
    return tok == "en" || tok == "es" || tok == "fr" || tok == "de";
}

bool valid_text(const string &text) {
    if (text.empty() || text.size() > 120) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        int code = (int)(unsigned char)text[i];
        if (code < 32 || code > 126) {
            return false;
        }
        if (text[i] == '|') {
            return false;
        }
    }
    return true;
}

bool parse_text(const vector<string> &tokens, size_t start, string &out) {
    if (start >= tokens.size()) {
        return false;
    }
    string text;
    for (size_t i = start; i < tokens.size(); i += 1) {
        if (i > start) {
            text += " ";
        }
        text += tokens[i];
    }
    if (!valid_text(text)) {
        return false;
    }
    out = text;
    return true;
}

vector<string> err_line(const string &code) {
    vector<string> lines;
    lines.push_back("ERR " + code);
    return lines;
}
