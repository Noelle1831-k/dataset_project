#include "common.hpp"

using namespace std;
using namespace engine;

string engine::trim_text(const string &line) {
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) {
        ++first;
    }
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) {
        --last;
    }
    return line.substr(first, last - first);
}

string engine::upper_text(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        size_t start = index;
        while (index < line.size() &&
               !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool engine::parse_pairs(const vector<string> &tokens,
                         map<string, string> &pairs) {
    pairs.clear();
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) {
            return false;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (pairs.count(key) != 0) {
            return false;
        }
        pairs[key] = value;
    }
    return true;
}

bool engine::parse_uint(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        int digit = ch - '0';
        if (value > (numeric_limits<i64>::max() - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::parse_uint(const string &text, i64 low, i64 &out) {
    return parse_uint(text, low, numeric_limits<i64>::max(), out);
}

bool engine::valid_name(const string &text, size_t low, size_t high) {
    if (text.size() < low || text.size() > high) {
        return false;
    }
    for (char ch : text) {
        unsigned char raw = static_cast<unsigned char>(ch);
        if (!isalnum(raw) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string engine::err_text(Status status) {
    switch (status) {
    case Status::BadArg: return "ERR ARG";
    case Status::NotFound: return "ERR NOT_FOUND";
    case Status::Duplicate: return "ERR DUPLICATE";
    case Status::BadMode: return "ERR MODE";
    case Status::Bounds: return "ERR BOUNDS";
    case Status::Field: return "ERR FIELD";
    case Status::Version: return "ERR VERSION";
    case Status::NoRoute: return "ERR NO_ROUTE";
    case Status::Syntax: return "ERR SYNTAX";
    default: return "ERR INTERNAL";
    }
}
