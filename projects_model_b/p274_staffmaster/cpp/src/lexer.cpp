#include "common.hpp"
using namespace std;
using namespace engine;

static ParsedLine blank_line() { ParsedLine out; out.kind = ParsedLine::Kind::Blank; return out; }
static ParsedLine bad_line() { ParsedLine out; out.kind = ParsedLine::Kind::Error; return out; }

ParsedLine engine::parse_line(const string& line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) begin += 1;
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) end -= 1;
    if (begin == end) return blank_line();
    if (end - begin > 240) return bad_line();
    vector<string> raw;
    size_t cursor = begin;
    while (cursor < end) {
        while (cursor < end && isspace(static_cast<unsigned char>(line[cursor]))) cursor += 1;
        size_t start = cursor;
        while (cursor < end && !isspace(static_cast<unsigned char>(line[cursor]))) cursor += 1;
        if (start < cursor) raw.push_back(line.substr(start, cursor - start));
    }
    if (raw.empty()) return blank_line();
    ParsedLine out;
    out.kind = ParsedLine::Kind::Token;
    out.token.command = raw[0];
    for (char& ch : out.token.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t i = 1; i < raw.size(); i += 1) {
        const string& item = raw[i];
        size_t eq = item.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == item.size() || item.find('=', eq + 1) != string::npos) return bad_line();
        string key = item.substr(0, eq);
        for (char& ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key.empty() || out.token.kv.count(key) != 0) return bad_line();
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_') return bad_line();
        }
        out.token.kv[key] = item.substr(eq + 1);
        out.token.keys.push_back(key);
    }
    return out;
}

bool engine::parse_int(const string& value, i64 low, i64 high, i64& out) {
    if (value.empty() || value.size() > 12) return false;
    size_t at = 0;
    bool negative = false;
    if (value[0] == '+' || value[0] == '-') {
        negative = value[0] == '-';
        at = 1;
    }
    if (at == value.size()) return false;
    i64 number = 0;
    for (size_t i = at; i < value.size(); i += 1) {
        if (!isdigit(static_cast<unsigned char>(value[i]))) return false;
        number = number * 10 + (value[i] - '0');
        if (number > 1000000000000LL) return false;
    }
    if (negative) number = -number;
    if (number < low || number > high) return false;
    out = number;
    return true;
}

std::optional<string> engine::parse_id(const string& value) {
    if (value.size() < 8 || value.size() > 32) return std::nullopt;
    for (char ch : value) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_') return std::nullopt;
    }
    return value;
}

std::optional<string> engine::parse_task(const string& value) {
    if (value.empty() || value.size() > 24) return std::nullopt;
    for (char ch : value) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_') return std::nullopt;
    }
    return value;
}

std::optional<string> engine::parse_role(const string& value) {
    if (value == "engineer" || value == "sales" || value == "support") return value;
    return std::nullopt;
}

bool engine::only_keys(const Token& token, std::initializer_list<const char*> allowed) {
    for (const string& key : token.keys) {
        bool found = false;
        for (const char* item : allowed) if (key == item) found = true;
        if (!found) return false;
    }
    return true;
}

bool engine::require_keys(const Token& token, std::initializer_list<const char*> required) {
    for (const char* item : required) if (token.kv.count(item) == 0) return false;
    return true;
}
