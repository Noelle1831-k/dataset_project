#include "common.hpp"

using namespace std;

namespace engine {

bool is_int_literal(const string &text) {
    if (text.empty()) {
        return false;
    }
    size_t start = (text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

Line tokenize(const string &raw) {
    Line line;
    istringstream stream(raw);
    string head;
    if (!(stream >> head)) {
        line.code = "EMPTY";
        return line;
    }
    for (size_t i = 0; i < head.size(); ++i) {
        if (head[i] < 'A' || head[i] > 'Z') {
            line.code = "SYNTAX";
            return line;
        }
    }
    string token;
    while (stream >> token) {
        size_t cut = token.find('=');
        if (cut == string::npos || cut == 0 || cut == token.size() - 1 ||
            token.find('=', cut + 1) != string::npos) {
            line.code = "SYNTAX";
            return line;
        }
        string key = token.substr(0, cut);
        string value = token.substr(cut + 1);
        for (size_t i = 0; i < key.size(); ++i) {
            bool ok = (key[i] >= 'a' && key[i] <= 'z') || key[i] == '_';
            if (!ok) {
                line.code = "SYNTAX";
                return line;
            }
        }
        if (line.pairs.find(key) != line.pairs.end()) {
            line.code = "SYNTAX";
            return line;
        }
        line.pairs[key] = value;
    }
    line.ok = true;
    line.cmd = head;
    return line;
}

bool int_field(const map<string, string> &pairs, const string &key, i64 low, i64 high,
               i64 &out, string &code, bool required) {
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        code = required ? "ARG" : "";
        return !required;
    }
    const string &text = it->second;
    if (!is_int_literal(text)) {
        code = "ARG";
        return false;
    }
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        i64 digit = text[i] - '0';
        if (value > (numeric_limits<i64>::max() - digit) / 10) {
            code = "RANGE";
            return false;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        code = "RANGE";
        return false;
    }
    out = value;
    code = "";
    return true;
}

bool word_field(const map<string, string> &pairs, const string &key,
                const vector<string> &allowed, string &out, string &code, bool required) {
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        code = required ? "ARG" : "";
        return !required;
    }
    if (find(allowed.begin(), allowed.end(), it->second) == allowed.end()) {
        code = "ARG";
        return false;
    }
    out = it->second;
    code = "";
    return true;
}

bool no_extra_keys(const map<string, string> &pairs, const vector<string> &allowed) {
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return false;
        }
    }
    return true;
}

bool pattern_id(const string &text, size_t max_len) {
    if (text.empty() || text.size() > max_len) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < text.size(); ++i) {
        bool ok = (text[i] >= 'a' && text[i] <= 'z') ||
                  (text[i] >= '0' && text[i] <= '9') || text[i] == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
