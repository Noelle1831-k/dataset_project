// Line tokenizer and strict decimal integer parsing helpers.

#include "app.hpp"

using namespace std;

namespace ts {

string trim(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end) {
        char ch = text[begin];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != '\f' && ch != '\v') {
            break;
        }
        begin += 1;
    }
    while (end > begin) {
        char ch = text[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != '\f' && ch != '\v') {
            break;
        }
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

bool is_blank(const string &line) {
    return trim(line).empty();
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string body = trim(line);
    size_t i = 0;
    while (i < body.size()) {
        while (i < body.size() && (body[i] == ' ' || body[i] == '\t')) {
            i += 1;
        }
        size_t start = i;
        while (i < body.size() && body[i] != ' ' && body[i] != '\t') {
            i += 1;
        }
        if (i > start) {
            parts.push_back(body.substr(start, i - start));
        }
    }
    return parts;
}

bool parse_int(const string &text, int *out) {
    if (text.empty()) {
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        i = 1;
    }
    if (i >= text.size()) {
        return false;
    }
    long long value = 0;
    for (; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    *out = (int)(negative ? -value : value);
    return true;
}

bool parse_uint(const string &text, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value <= 0) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_title(const string &title) {
    if (title.empty() || title.size() > 64) {
        return false;
    }
    for (size_t i = 0; i < title.size(); i += 1) {
        if ((unsigned char)title[i] < 32) {
            return false;
        }
    }
    return true;
}

string join_title(const vector<string> &parts, int head) {
    if ((int)parts.size() <= head) {
        return "";
    }
    string title;
    for (int i = head; i < (int)parts.size(); i += 1) {
        if (i > head) {
            title += " ";
        }
        title += parts[i];
    }
    return title;
}

string to_lower(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'A' && out[i] <= 'Z') {
            out[i] = (char)(out[i] - 'A' + 'a');
        }
    }
    return out;
}

}
