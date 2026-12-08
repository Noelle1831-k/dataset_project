#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::split_line(const string &raw) {
    vector<string> tokens;
    size_t index = 0;
    while (index < raw.size()) {
        while (index < raw.size() && isspace(static_cast<unsigned char>(raw[index]))) ++index;
        size_t start = index;
        while (index < raw.size() && !isspace(static_cast<unsigned char>(raw[index]))) ++index;
        if (start < index) tokens.push_back(raw.substr(start, index - start));
    }
    return tokens;
}

Args engine::decode_args(const vector<string> &tokens, const vector<string> &allowed,
                         const vector<string> &required) {
    Args result;
    for (size_t index = 1; index < tokens.size(); ++index) {
        size_t at = tokens[index].find('=');
        if (at == string::npos) {
            result.error = "BAD_SYNTAX";
            return result;
        }
        string key = tokens[index].substr(0, at);
        string value = tokens[index].substr(at + 1);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        bool known = find(allowed.begin(), allowed.end(), key) != allowed.end();
        if (key.empty() || value.empty() || !known || result.values.count(key)) {
            result.error = "BAD_ARG";
            return result;
        }
        result.values[key] = value;
    }
    for (const string &key : required) {
        if (!result.values.count(key)) {
            result.error = "BAD_ARG";
            return result;
        }
    }
    return result;
}

bool engine::parse_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) return false;
    size_t index = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (index == text.size()) return false;
    i64 value = 0;
    for (; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) return false;
        int digit = text[index] - '0';
        if (value > (LLONG_MAX - digit) / 10) return false;
        value = value * 10 + digit;
    }
    if (text[0] == '-') value = -value;
    if (value < low || value > high) return false;
    out = value;
    return true;
}

optional<string> engine::parse_ident(const string &text) {
    if (text.empty() || text.size() > 32) return nullopt;
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return nullopt;
    }
    return text;
}

optional<string> engine::parse_kind(const string &text) {
    string kind = text;
    for (char &ch : kind) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (kind == "light" || kind == "medium" || kind == "heavy") return kind;
    return nullopt;
}

bool engine::parse_bool(const string &text, bool &out) {
    if (text == "true") { out = true; return true; }
    if (text == "false") { out = false; return true; }
    return false;
}
