#include "common.hpp"
using namespace std;
using namespace engine;

Tokenized engine::lex_line(const string& raw) {
    Tokenized result;
    string clean = raw;
    if (!clean.empty() && clean.back() == '\r') clean.pop_back();
    const auto first = clean.find_first_not_of(" \t");
    if (first == string::npos) {
        result.valid = true;
        return result;
    }
    const auto last = clean.find_last_not_of(" \t");
    clean = clean.substr(first, last - first + 1);
    for (char ch : clean) {
        if (iscntrl(static_cast<unsigned char>(ch))) return result;
    }
    istringstream stream(clean);
    string part;
    while (stream >> part) result.parts.push_back(part);
    result.valid = true;
    return result;
}

bool engine::lex_integer(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty() || text.size() > 10) return false;
    i64 value = 0;
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) return false;
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) return false;
    out = value;
    return true;
}

bool engine::lex_ident(const string& text, size_t limit, string& out) {
    if (text.empty() || text.size() > limit) return false;
    string normalized;
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
        normalized.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    out = normalized;
    return true;
}

bool engine::lex_status(const string& text, string& out) {
    string value;
    for (char ch : text) value.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    if (value != "OPEN" && value != "CLOSED" && value != "ANY") return false;
    out = value;
    return true;
}

bool engine::lex_options(const vector<string>& parts, const set<string>& keys,
                         map<string, string>& out) {
    for (const string& token : parts) {
        const auto split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) return false;
        const string key = token.substr(0, split);
        const string value = token.substr(split + 1);
        if (keys.count(key) == 0 || out.count(key) != 0) return false;
        out[key] = value;
    }
    return true;
}
