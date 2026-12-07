#include "common.hpp"
using namespace std;
using namespace engine;

static bool valid_key(const string &key) {
    if (key.empty() || key.size() > 32) return false;
    for (char ch : key) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!(islower(value) || isdigit(value) || ch == '_')) return false;
    }
    return true;
}

ParseResult engine::tokenize_line(const string &line) {
    ParseResult result;
    stringstream stream(line);
    vector<string> parts;
    string item;
    while (stream >> item) parts.push_back(item);
    if (parts.empty()) {
        result.blank = true;
        return result;
    }
    string command = parts[0];
    bool upper = !command.empty();
    for (char ch : command) {
        if (!isupper(static_cast<unsigned char>(ch))) upper = false;
    }
    if (!upper || parts.size() > 17) {
        result.ok = false;
        result.error = "SYNTAX";
        return result;
    }
    result.command = command;
    vector<string> seen;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &raw = parts[index];
        size_t first = raw.find('=');
        if (first == string::npos || raw.find('=', first + 1) != string::npos) {
            result.ok = false;
            result.error = "SYNTAX";
            return result;
        }
        string key = raw.substr(0, first);
        string value = raw.substr(first + 1);
        if (!valid_key(key) || value.empty()) {
            result.ok = false;
            result.error = "SYNTAX";
            return result;
        }
        if (raw.size() > 64) {
            result.ok = false;
            result.error = "RANGE";
            return result;
        }
        if (find(seen.begin(), seen.end(), key) != seen.end()) {
            result.ok = false;
            result.error = "DUP_ARG";
            return result;
        }
        seen.push_back(key);
        result.pairs.push_back({key, value});
    }
    return result;
}

IntResult engine::decode_int(const string &text, i64 low, i64 high) {
    IntResult result;
    if (text.empty()) {
        result.error = "TYPE";
        return result;
    }
    size_t start = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') sign = -1;
        start = 1;
    }
    if (start >= text.size()) {
        result.error = "TYPE";
        return result;
    }
    string body = text.substr(start);
    for (char ch : body) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            result.error = "TYPE";
            return result;
        }
    }
    if (body.size() > 12) {
        result.error = "RANGE";
        return result;
    }
    i64 value = sign * static_cast<i64>(stoll(body));
    if (value < low || value > high) {
        result.error = "RANGE";
        return result;
    }
    result.ok = true;
    result.value = value;
    return result;
}

TextResult engine::decode_id(const string &text) {
    TextResult result;
    if (text.empty() || text.size() > 32) {
        result.error = "TYPE";
        return result;
    }
    for (char ch : text) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!(isalnum(value) || ch == '_' || ch == '-')) {
            result.error = "TYPE";
            return result;
        }
    }
    result.ok = true;
    result.value = text;
    return result;
}

TextResult engine::decode_lang(const string &text) {
    TextResult result;
    if (text.size() < 2 || text.size() > 6) {
        result.error = "TYPE";
        return result;
    }
    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            result.error = "TYPE";
            return result;
        }
    }
    result.ok = true;
    result.value = text;
    return result;
}
