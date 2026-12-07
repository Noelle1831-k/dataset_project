#include "common.hpp"
using namespace std;
using namespace engine;

static bool keyChars(const string &text) {
    for (char ch : text) {
        if (!isTokenChar(ch)) {
            return false;
        }
    }
    return true;
}

string engine::trim(const string &text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) {
        ++first;
    }
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) {
        --last;
    }
    return text.substr(first, last - first);
}

string engine::upperCase(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool engine::isTokenChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
        || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

ParsedLine engine::parseLine(const string &line) {
    ParsedLine parsed;
    string text = trim(line);
    if (text.empty() || text[0] == '#') {
        return parsed;
    }
    istringstream stream(text);
    string token;
    stream >> token;
    parsed.command = upperCase(token);
    while (stream >> token) {
        if (static_cast<int>(count(token.begin(), token.end(), '=')) != 1) {
            throw EngineError("SYNTAX");
        }
        size_t split = token.find('=');
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (key.empty() || value.empty() || parsed.args.find(key) != parsed.args.end()
            || !keyChars(key)) {
            throw EngineError("SYNTAX");
        }
        parsed.args[key] = value;
    }
    return parsed;
}

void engine::requireKeys(const unordered_map<string, string> &args,
                         const vector<string> &required) {
    if (args.size() != required.size()) {
        throw EngineError("ARGS");
    }
    for (const string &key : required) {
        if (args.find(key) == args.end()) {
            throw EngineError("ARGS");
        }
    }
    for (const pair<const string, string> &item : args) {
        if (find(required.begin(), required.end(), item.first) == required.end()) {
            throw EngineError("ARGS");
        }
    }
}

i64 engine::decodeInt(const unordered_map<string, string> &args,
                      const string &key, i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end() || found->second.empty()) {
        throw EngineError("ARGS");
    }
    const string &value = found->second;
    size_t index = 0;
    bool negative = false;
    if (value[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= value.size()) {
        throw EngineError("ARGS");
    }
    i64 number = 0;
    for (; index < value.size(); ++index) {
        char ch = value[index];
        if (ch < '0' || ch > '9') {
            throw EngineError("ARGS");
        }
        int digit = ch - '0';
        if (number > (LLONG_MAX - digit) / 10) {
            throw EngineError("ARGS");
        }
        number = number * 10 + digit;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        throw EngineError("ARGS");
    }
    return number;
}

string engine::decodeChoice(const unordered_map<string, string> &args,
                            const string &key, const vector<string> &choices) {
    auto found = args.find(key);
    if (found == args.end()
        || find(choices.begin(), choices.end(), found->second) == choices.end()) {
        throw EngineError("ARGS");
    }
    return found->second;
}

string engine::decodeId(const unordered_map<string, string> &args,
                        const string &key, size_t maximum) {
    auto found = args.find(key);
    if (found == args.end() || found->second.empty() || found->second.size() > maximum
        || !keyChars(found->second)) {
        throw EngineError("ARGS");
    }
    return found->second;
}
