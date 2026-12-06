#include "app.hpp"

using namespace std;

bool is_ident(const string &tok) {
    if (tok.size() < 1 || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!(alpha || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool is_field(const string &tok) {
    if (tok.size() < 1 || tok.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        if (tok[i] < 'a' || tok[i] > 'z') {
            return false;
        }
    }
    return true;
}

bool is_role(const string &tok) {
    return tok == "student" || tok == "grad" || tok == "pro";
}

bool parse_int(const string &tok, int &value) {
    if (tok.size() < 1 || tok.size() > 8) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
    }
    if (start == tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); ++i) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    value = stoi(tok);
    return true;
}

bool in_range(const string &tok, int low, int high, int &value) {
    int parsed = 0;
    if (!parse_int(tok, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

string normalize_text(const vector<string> &words, bool &ok) {
    ok = false;
    if (words.empty()) {
        return "";
    }
    string raw;
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) {
            raw.push_back(' ');
        }
        raw += words[i];
    }
    if (raw.size() > 60) {
        return "";
    }
    for (size_t i = 0; i < raw.size(); ++i) {
        char ch = raw[i];
        if (ch == ' ') {
            continue;
        }
        int code = static_cast<int>(ch);
        if (code < 33 || code > 126 || ch == '"' || ch == '\\') {
            return "";
        }
    }
    ok = true;
    return raw;
}

string trim_copy(const string &line) {
    size_t start = 0;
    while (start < line.size() && isspace(static_cast<unsigned char>(line[start]))) {
        start += 1;
    }
    size_t finish = line.size();
    while (finish > start && isspace(static_cast<unsigned char>(line[finish - 1]))) {
        finish -= 1;
    }
    return line.substr(start, finish - start);
}

vector<string> split_line(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int compare_ident(const string &left, const string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}
