#include "common.hpp"
using namespace std;
using namespace engine;

static bool valid_word(const string& text) {
    if (text.empty()) return false;
    for (unsigned char ch : text) {
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

ParsedLine engine::lex_line(const string& line) {
    ParsedLine result;
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) return result;
    result.has_command = true;
    if (!valid_word(parts[0]) || parts[0].find('=') != string::npos) {
        result.error = "ERR SYNTAX";
        result.has_command = false;
        return result;
    }
    result.command = parts[0];
    for (size_t index = 1; index < parts.size(); ++index) {
        const string& part = parts[index];
        size_t equal_at = part.find('=');
        if (equal_at == string::npos || part.find('=', equal_at + 1) != string::npos) {
            result.error = "ERR SYNTAX";
            result.has_command = false;
            return result;
        }
        string key = part.substr(0, equal_at);
        string value = part.substr(equal_at + 1);
        if (!valid_word(key) || !valid_word(value) || result.args.count(key)) {
            result.error = "ERR SYNTAX";
            result.has_command = false;
            return result;
        }
        result.args[key] = value;
    }
    return result;
}

string engine::check_keys(const Args& args,
        initializer_list<string> allowed, initializer_list<string> required) {
    for (const auto& pair : args) {
        if (find(allowed.begin(), allowed.end(), pair.first) == allowed.end()) {
            return "ERR ARG";
        }
    }
    for (const string& key : required) {
        if (args.find(key) == args.end()) return "ERR ARG";
    }
    return "";
}

IntArg engine::read_int(const Args& args, const string& key, bool required,
        i64 fallback, i64 low, i64 high) {
    IntArg result;
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            result.ok = false;
            result.error = "ERR ARG";
        } else {
            result.value = fallback;
        }
        return result;
    }
    result.present = true;
    const string& raw = found->second;
    if (raw.empty() || raw == "-") {
        result.ok = false;
        result.error = "ERR ARG";
        return result;
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        result.ok = false;
        result.error = "ERR ARG";
        return result;
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            result.ok = false;
            result.error = "ERR ARG";
            return result;
        }
    }
    errno = 0;
    char* end = nullptr;
    long long value = strtoll(raw.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0') {
        result.ok = false;
        result.error = "ERR RANGE";
        return result;
    }
    if (value < low || value > high) {
        result.ok = false;
        result.error = "ERR RANGE";
        return result;
    }
    result.value = static_cast<i64>(value);
    return result;
}

TextArg engine::read_text(const Args& args, const string& key, bool required) {
    TextArg result;
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            result.ok = false;
            result.error = "ERR ARG";
        }
        return result;
    }
    result.present = true;
    result.value = found->second;
    if (!valid_word(result.value) || result.value.size() > 32) {
        result.ok = false;
        result.error = "ERR ARG";
    }
    return result;
}
