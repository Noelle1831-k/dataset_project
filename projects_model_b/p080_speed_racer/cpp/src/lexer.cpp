#include "common.hpp"
using namespace std;
using namespace engine;

constexpr size_t MAX_TOKENS = 12;

bool engine::lex_parse_line(const string &line, CommandLine &command, string &error) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) return false;
    if (parts.size() > MAX_TOKENS) {
        error = "SYNTAX";
        return false;
    }
    string verb = parts[0];
    transform(verb.begin(), verb.end(), verb.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    for (char c : verb) {
        if (!isalpha(static_cast<unsigned char>(c))) {
            error = "SYNTAX";
            return false;
        }
    }
    map<string, string> args;
    for (size_t i = 1; i < parts.size(); ++i) {
        size_t at = parts[i].find('=');
        if (at == string::npos || at == 0 || at + 1 == parts[i].size()) {
            error = "SYNTAX";
            return false;
        }
        string key = parts[i].substr(0, at);
        if (args.find(key) != args.end()) {
            error = "SYNTAX";
            return false;
        }
        args[key] = parts[i].substr(at + 1);
    }
    command = {verb, args};
    return true;
}

bool engine::lex_parse_int(const string &value, i64 low, i64 high, i64 &result) {
    if (value.empty() || value.size() > 9) return false;
    for (char c : value) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    i64 parsed = stoll(value);
    if (parsed < low || parsed > high) return false;
    result = parsed;
    return true;
}

bool engine::lex_valid_id(const string &value, string &result) {
    if (value.empty() || value.size() > 12) return false;
    for (char c : value) {
        if (!isalnum(static_cast<unsigned char>(c))) return false;
    }
    result = value;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return true;
}

string engine::lex_choice(const string &value, const unordered_set<string> &allowed) {
    string token = value;
    transform(token.begin(), token.end(), token.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return allowed.count(token) == 0 ? "" : token;
}

bool engine::lex_require_keys(const map<string, string> &args,
                              const vector<string> &required) {
    for (const string &key : required) {
        if (args.find(key) == args.end()) return false;
    }
    return args.size() == required.size();
}

bool engine::lex_require_keys(const map<string, string> &args,
                              const vector<string> &required,
                              const vector<string> &optional) {
    unordered_set<string> allowed;
    for (const string &key : required) {
        if (args.find(key) == args.end()) return false;
        allowed.insert(key);
    }
    for (const string &key : optional) allowed.insert(key);
    for (const auto &entry : args) {
        if (allowed.count(entry.first) == 0) return false;
    }
    return true;
}
