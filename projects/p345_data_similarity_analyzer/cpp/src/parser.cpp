#include "app.hpp"

using namespace std;

bool is_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

bool is_valid_id(const string &text) {
    if (text.size() < 1 || text.size() > (size_t)ID_LEN) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (!(is_alnum(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool is_valid_token(const string &text) {
    if (text.size() < 1 || text.size() > (size_t)TOKEN_LEN) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (!(is_alnum(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_uint(const string &text, long long *out) {
    if (text.size() < 1 || text.size() > 6) {
        return false;
    }
    long long value = 0;
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    *out = value;
    return true;
}

string parse_metric(const string &text) {
    if (text == "jaccard" || text == "cosine" || text == "dice") {
        return text;
    }
    return "";
}

bool valid_tokens(const vector<string> &tokens) {
    if (tokens.size() < 1 || tokens.size() > (size_t)MAX_ADD) {
        return false;
    }
    for (const string &token : tokens) {
        if (!is_valid_token(token)) {
            return false;
        }
    }
    return true;
}

vector<string> split_line(const string &line) {
    vector<string> words;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        words.push_back(line.substr(start, index - start));
    }
    return words;
}
