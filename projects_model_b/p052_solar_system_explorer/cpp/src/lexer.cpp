#include "common.hpp"

using namespace std;
using namespace engine;

ParseError::ParseError(const string &value) : runtime_error(value), code(value) {}
OpError::OpError(const string &value) : runtime_error(value), code(value) {}

Parsed engine::tokenize(const string &line) {
    Parsed parsed;
    istringstream stream(line);
    string word;
    if (!(stream >> word)) return parsed;
    parsed.command = word;
    transform(parsed.command.begin(), parsed.command.end(), parsed.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    while (stream >> word) {
        if (count(word.begin(), word.end(), '=') != 1) throw ParseError("SYNTAX");
        const size_t split = word.find('=');
        if (split == 0 || split + 1 == word.size()) throw ParseError("SYNTAX");
        string key = word.substr(0, split);
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (parsed.options.count(key) != 0) throw ParseError("SYNTAX");
        parsed.options[key] = word.substr(split + 1);
    }
    return parsed;
}

void engine::allow_only(const OptMap &options, const vector<string> &allowed) {
    for (const auto &entry : options) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) throw ParseError("SYNTAX");
    }
}

i64 engine::int_arg(const OptMap &options, const string &key, i64 low, i64 high) {
    const auto found = options.find(key);
    if (found == options.end()) throw ParseError("ARG");
    i64 value = 0;
    size_t consumed = 0;
    try {
        value = stoll(found->second, &consumed);
    } catch (const exception &) {
        throw ParseError("ARG");
    }
    if (consumed != found->second.size() || value < low || value > high) throw ParseError("ARG");
    return value;
}

i64 engine::int_arg(const OptMap &options, const string &key, i64 low, i64 high, i64 fallback) {
    if (options.count(key) == 0) return fallback;
    return int_arg(options, key, low, high);
}

string engine::text_arg(const OptMap &options, const string &key, size_t maximum) {
    const auto found = options.find(key);
    if (found == options.end() || found->second.empty() || found->second.size() > maximum) {
        throw ParseError("ARG");
    }
    return found->second;
}

string engine::enum_arg(const OptMap &options, const string &key,
                        const vector<string> &allowed, size_t maximum) {
    const string value = text_arg(options, key, maximum);
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) throw ParseError("ARG");
    return value;
}

string engine::mission_id(const OptMap &options) {
    const string value = text_arg(options, "id", 8);
    for (const char ch : value) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9'))) throw ParseError("ARG");
    }
    return value;
}
