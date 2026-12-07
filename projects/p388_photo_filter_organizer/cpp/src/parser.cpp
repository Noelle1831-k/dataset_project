#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() &&
               (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r' ||
                line[pos] == '\n')) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t' &&
               line[pos] != '\r' && line[pos] != '\n') {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool parse_int_strict(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (size_t idx = start; idx < text.size(); idx += 1) {
        if (text[idx] < '0' || text[idx] > '9') {
            return false;
        }
    }
    try {
        long long value = stoll(text);
        if (value < INT_MIN || value > INT_MAX) {
            return false;
        }
        out = static_cast<int>(value);
        return true;
    } catch (...) {
        return false;
    }
}

bool valid_token(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (size_t idx = 0; idx < text.size(); idx += 1) {
        char ch = text[idx];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_tag(const string &text) {
    return valid_token(text, 16);
}

bool parse_tags(const string &text, vector<string> &tags, string &error) {
    tags.clear();
    error = "";
    if (text == "-") {
        return true;
    }
    if (text.empty() || text.size() > 127) {
        error = "ERR TAGS";
        return false;
    }
    vector<string> parts;
    size_t start = 0;
    while (start <= text.size()) {
        size_t comma = text.find(',', start);
        if (comma == string::npos) {
            parts.push_back(text.substr(start));
            break;
        }
        parts.push_back(text.substr(start, comma - start));
        start = comma + 1;
    }
    if (parts.size() > 6) {
        error = "ERR TAGS";
        return false;
    }
    for (const string &part : parts) {
        if (!valid_tag(part)) {
            error = "ERR TAGS";
            return false;
        }
        for (const string &seen : tags) {
            if (seen == part) {
                error = "ERR TAGS";
                return false;
            }
        }
        tags.push_back(part);
    }
    return true;
}

string join_tags(const vector<string> &tags) {
    if (tags.empty()) {
        return "-";
    }
    string result = tags[0];
    for (size_t idx = 1; idx < tags.size(); idx += 1) {
        result += ",";
        result += tags[idx];
    }
    return result;
}

bool within_range(int value, int low, int high) {
    return value >= low && value <= high;
}
