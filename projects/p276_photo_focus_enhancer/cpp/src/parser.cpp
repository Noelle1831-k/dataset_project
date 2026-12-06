#include "app.hpp"

#include <cctype>

using namespace std;

bool valid_id(const string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-') {
        if (token.size() == 1) {
            return false;
        }
        negative = true;
        start = 1;
    }
    long long number = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000LL) {
            return false;
        }
    }
    value = negative ? -number : number;
    return true;
}

bool parse_ints(const vector<string> &args, int count, vector<long long> &values) {
    if (static_cast<int>(args.size()) != count) {
        return false;
    }
    values.clear();
    for (const string &token : args) {
        long long value = 0;
        if (!parse_int(token, value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

bool parse_line(const string &line, ParsedLine &out) {
    out.command.clear();
    out.args.clear();
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    if (begin == end || line[begin] == '#') {
        return false;
    }
    size_t pos = begin;
    while (pos < end && !isspace(static_cast<unsigned char>(line[pos]))) {
        out.command.push_back(static_cast<char>(toupper(static_cast<unsigned char>(line[pos]))));
        pos += 1;
    }
    while (pos < end) {
        while (pos < end && isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= end) {
            break;
        }
        size_t start = pos;
        while (pos < end && !isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        out.args.push_back(line.substr(start, pos - start));
    }
    return true;
}
