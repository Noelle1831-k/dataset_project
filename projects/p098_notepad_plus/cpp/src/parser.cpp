#include "app.hpp"

using namespace std;

string strip_eol(const string &raw) {
    string text = raw;
    if (!text.empty() && text.back() == '\n') {
        text.pop_back();
    }
    if (!text.empty() && text.back() == '\r') {
        text.pop_back();
    }
    return text;
}

bool line_blank(const string &line) {
    for (char ch : line) {
        if (ch != ' ' && ch != '\t' && ch != '\r') {
            return false;
        }
    }
    return true;
}

bool split_head(const string &line, int count, vector<string> &fields, string &rest) {
    size_t pos = 0;
    const size_t size = line.size();
    while (pos < size && (line[pos] == ' ' || line[pos] == '\t')) {
        pos += 1;
    }
    fields.clear();
    while (static_cast<int>(fields.size()) < count) {
        if (pos >= size) {
            return false;
        }
        const size_t start = pos;
        while (pos < size && line[pos] != ' ' && line[pos] != '\t') {
            pos += 1;
        }
        fields.push_back(line.substr(start, pos - start));
        if (static_cast<int>(fields.size()) < count) {
            while (pos < size && (line[pos] == ' ' || line[pos] == '\t')) {
                pos += 1;
            }
        }
    }
    if (pos < size) {
        pos += 1;
    }
    rest = line.substr(pos);
    return true;
}

bool parse_uint(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    long long total = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 2147483647LL) {
            return false;
        }
    }
    value = static_cast<int>(total);
    return true;
}

bool fixed_fields(const string &line, int count, vector<string> &fields) {
    string rest;
    if (!split_head(line, count, fields, rest)) {
        return false;
    }
    if (!line_blank(rest)) {
        return false;
    }
    return true;
}
