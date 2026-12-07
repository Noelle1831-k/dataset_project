#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::parse_int(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    if (start >= text.size() || text.size() - start > 10) {
        return false;
    }
    i64 parsed = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < MIN_VALUE || parsed > MAX_VALUE) {
        return false;
    }
    value = parsed;
    return true;
}

bool engine::digits_only(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool engine::valid_id(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::valid_name(const string &text) {
    return valid_id(text, 32);
}

i64 engine::trunc_div(i64 numerator, i64 denominator) {
    if (denominator <= 0) {
        return 0;
    }
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

string engine::render_err(const string &code) {
    return "ERR " + code;
}
