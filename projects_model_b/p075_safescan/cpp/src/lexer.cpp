#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const char GAP_CHARS[] = " \t\r\n\v\f";

bool is_gap(char ch) {
    return strchr(GAP_CHARS, ch) != nullptr;
}

}

Parsed split_line(const string &line) {
    Parsed parsed;
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && is_gap(line[begin])) {
        begin += 1;
    }
    while (end > begin && is_gap(line[end - 1])) {
        end -= 1;
    }
    if (begin >= end || end - begin > 512) {
        return parsed;
    }
    vector<string> parts;
    size_t cursor = begin;
    while (cursor < end) {
        size_t stop = cursor;
        while (stop < end && !is_gap(line[stop])) {
            stop += 1;
        }
        parts.push_back(line.substr(cursor, stop - cursor));
        cursor = stop;
        while (cursor < end && is_gap(line[cursor])) {
            cursor += 1;
        }
    }
    if (parts.size() > 8) {
        return parsed;
    }
    parsed.valid = true;
    parsed.verb = parts[0];
    for (char &ch : parsed.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    parsed.args.assign(parts.begin() + 1, parts.end());
    return parsed;
}

bool parse_uint(const string &token, i64 low, i64 high, i64 &out) {
    if (token.empty() || token.size() > 13) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+') {
        start = 1;
        if (token.size() == 1) {
            return false;
        }
    }
    if (token[0] == '-') {
        return false;
    }
    string digits = token.substr(start);
    for (char ch : digits) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    if (digits.size() > 1 && digits[0] == '0') {
        return false;
    }
    i64 value = 0;
    for (char ch : digits) {
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parse_id(const string &token, string &out) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (code >= 128 || !isalnum(code)) {
            return false;
        }
    }
    out = token;
    return true;
}

bool parse_path(const string &token, string &out) {
    if (token.empty() || token.size() > 48) {
        return false;
    }
    for (char ch : token) {
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    out = token;
    return true;
}

bool parse_mode(const string &token, const vector<string> &allowed, string &out) {
    string mode = token;
    for (char &ch : mode) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (find(allowed.begin(), allowed.end(), mode) == allowed.end()) {
        return false;
    }
    out = mode;
    return true;
}

}
