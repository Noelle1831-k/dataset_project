#include "common.hpp"
using namespace std;
using namespace engine;

ParsedLine engine::parse_pairs(const string& line) {
    ParsedLine parsed;
    istringstream stream(line);
    string token;
    bool first = true;
    while (stream >> token) {
        if (first) {
            parsed.cmd = token;
            first = false;
            continue;
        }
        const size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        const string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        if (parsed.pairs.find(key) != parsed.pairs.end()) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        parsed.pairs[key] = value;
    }
    if (parsed.cmd.empty()) parsed.error = "SYNTAX";
    return parsed;
}

bool engine::parse_int(const string& text, i64 lo, i64 hi, i64& out, string& error) {
    size_t index = 0;
    bool negative = false;
    if (index < text.size() && (text[index] == '+' || text[index] == '-')) {
        negative = text[index] == '-';
        index += 1;
    }
    if (index >= text.size()) {
        error = "ARG";
        return false;
    }
    i64 number = 0;
    bool huge = false;
    for (; index < text.size(); ++index) {
        const char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            error = "ARG";
            return false;
        }
        if (number > 1000000000LL) {
            huge = true;
        } else {
            number = number * 10 + (ch - '0');
        }
    }
    if (huge) {
        error = "RANGE";
        return false;
    }
    if (negative) number = -number;
    if (number < lo || number > hi) {
        error = "RANGE";
        return false;
    }
    out = number;
    return true;
}

bool engine::valid_tag(const string& text, size_t limit) {
    if (text.empty() || text.size() > limit) return false;
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') return false;
    }
    return true;
}

string engine::require_keys(const map<string, string>& pairs,
                            const vector<string>& keys) {
    for (const string& key : keys) {
        if (pairs.find(key) == pairs.end()) return "ARG";
    }
    return "";
}

string engine::only_keys(const map<string, string>& pairs,
                         const vector<string>& allowed) {
    for (const auto& item : pairs) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            return "ARG";
        }
    }
    return "";
}
