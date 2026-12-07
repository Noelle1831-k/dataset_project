#include "common.hpp"

using namespace std;

namespace engine {
static bool wordChar(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
}

bool Args::has(const string &key) const {
    return values.find(key) != values.end();
}

const string &Args::get(const string &key) const {
    auto found = values.find(key);
    if (found == values.end()) throw CommandError("BAD_ARG");
    return found->second;
}

i64 parseInt(const string &text, i64 low, i64 high) {
    if (text.empty()) throw CommandError("BAD_ARG");
    string body = text;
    if (body[0] == '+') body.erase(body.begin());
    if (body.empty() || body[0] == '-') throw CommandError("BAD_ARG");
    for (char ch : body) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw CommandError("BAD_ARG");
    }
    i64 value = 0;
    try {
        value = stoll(body);
    } catch (const exception &) {
        throw CommandError("BAD_ARG");
    }
    if (value < low || value > high) throw CommandError("BAD_ARG");
    return value;
}

string decodeEnum(const string &text, initializer_list<const char *> allowed) {
    string value = text;
    for (char &ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (const char *candidate : allowed) {
        if (value == candidate) return value;
    }
    throw CommandError("BAD_ARG");
}

string decodeWord(const string &text, size_t maximum) {
    if (text.empty() || text.size() > maximum) throw CommandError("BAD_ARG");
    for (char ch : text) {
        if (!wordChar(ch)) throw CommandError("BAD_ARG");
    }
    return text;
}

void requireKeys(const Args &args, initializer_list<const char *> required,
                 initializer_list<const char *> optional) {
    set<string> allowed;
    for (const char *key : required) allowed.insert(key);
    for (const char *key : optional) allowed.insert(key);
    for (const auto &item : args.values) {
        if (allowed.find(item.first) == allowed.end()) throw CommandError("SYNTAX");
    }
    for (const char *key : required) {
        if (!args.has(key)) throw CommandError("BAD_ARG");
    }
}

Line parseLine(const string &raw) {
    Line result;
    result.blank = false;
    string trimmed = raw;
    size_t first = trimmed.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        result.blank = true;
        return result;
    }
    size_t last = trimmed.find_last_not_of(" \t\r\n");
    trimmed = trimmed.substr(first, last - first + 1);
    if (trimmed.size() > 1024) throw CommandError("SYNTAX");
    istringstream stream(trimmed);
    vector<string> parts;
    string part;
    while (stream >> part) parts.push_back(part);
    result.command = parts[0];
    for (char &ch : result.command) {
        if (!isalpha(static_cast<unsigned char>(ch))) throw CommandError("SYNTAX");
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &token = parts[index];
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) {
            throw CommandError("SYNTAX");
        }
        string key = token.substr(0, split);
        for (char &ch : key) {
            if (!isalpha(static_cast<unsigned char>(ch))) throw CommandError("SYNTAX");
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (result.args.has(key)) throw CommandError("SYNTAX");
        result.args.values[key] = token.substr(split + 1);
    }
    return result;
}
}  // namespace engine
