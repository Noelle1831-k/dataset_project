#include "common.hpp"

#include <algorithm>
#include <cctype>

using namespace std;
using namespace engine;

ParsedLine engine::tokenize_line(const string &raw) {
    ParsedLine line;
    size_t begin = 0;
    while (begin < raw.size()) {
        while (begin < raw.size() && isspace(static_cast<unsigned char>(raw[begin]))) {
            begin += 1;
        }
        size_t end = begin;
        while (end < raw.size() && !isspace(static_cast<unsigned char>(raw[end]))) {
            end += 1;
        }
        if (end > begin) {
            line.tokens.push_back(raw.substr(begin, end - begin));
        }
        begin = end;
    }
    if (!line.tokens.empty()) {
        line.command = line.tokens.front();
        for (char &ch : line.command) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
    }
    return line;
}

bool engine::parse_int(const string &token, i64 &out) {
    size_t start = 0;
    if (!token.empty() && token[0] == '-') {
        start = 1;
    }
    if (start >= token.size() || token.size() - start > 12) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    try {
        out = stoll(token);
    } catch (...) {
        return false;
    }
    return true;
}

bool engine::bounded_int(const string &token, i64 low, i64 high, i64 &out) {
    if (!parse_int(token, out)) {
        return false;
    }
    return out >= low && out <= high;
}

bool engine::valid_identifier(const string &token, size_t max_len) {
    if (token.empty() || token.size() > max_len) {
        return false;
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::expect_args(const ParsedLine &line, size_t count) {
    return line.tokens.size() == count + 1;
}
