#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <utility>

using namespace std;
using namespace engine;

namespace {
bool asciiLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool asciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

string lower(string text) {
    for (char& ch : text) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return text;
}
}  // namespace

ParsedLine engine::parseLine(const string& line) {
    ParsedLine result;
    if (static_cast<int>(line.size()) > MAX_LINE) {
        throw CommandError("SYNTAX");
    }
    stringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
        if (static_cast<int>(parts.size()) > MAX_TOKENS) {
            throw CommandError("SYNTAX");
        }
    }
    if (parts.empty()) {
        return result;
    }
    for (char ch : parts[0]) {
        if (!asciiLetter(ch)) {
            throw CommandError("SYNTAX");
        }
    }
    result.blank = false;
    result.command = parts[0];
    for (char& ch : result.command) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string& item = parts[index];
        size_t equal = item.find('=');
        if (equal == string::npos || item.find('=', equal + 1) != string::npos) {
            throw CommandError("SYNTAX");
        }
        string key = lower(item.substr(0, equal));
        string value = item.substr(equal + 1);
        if (!validName(key) || value.empty() || result.opts.count(key) != 0) {
            throw CommandError("SYNTAX");
        }
        bool keyOk = !key.empty() && key.size() <= 12;
        for (char ch : key) {
            if (!(ch >= 'a' && ch <= 'z') && ch != '_') {
                keyOk = false;
            }
        }
        if (!keyOk) {
            throw CommandError("SYNTAX");
        }
        result.opts[key] = value;
    }
    return result;
}

i64 engine::parseIntStrict(const string& raw) {
    if (raw.empty()) {
        throw CommandError("TYPE");
    }
    size_t start = 0;
    if (raw[0] == '+') {
        throw CommandError("TYPE");
    }
    if (raw[0] == '-') {
        start = 1;
    }
    if (start >= raw.size() || raw.size() - start > 5) {
        throw CommandError("TYPE");
    }
    i64 value = 0;
    for (size_t index = start; index < raw.size(); ++index) {
        if (!asciiDigit(raw[index])) {
            throw CommandError("TYPE");
        }
        value = value * 10 + (raw[index] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < -99999 || value > 99999) {
        throw CommandError("RANGE");
    }
    return value;
}

bool engine::validName(const string& text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!asciiLetter(ch) && !asciiDigit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

void engine::ensureOptions(const Options& opts,
                           initializer_list<const char*> allowed,
                           initializer_list<const char*> required) {
    for (const char* key : required) {
        if (opts.count(key) == 0) {
            throw CommandError("ARG");
        }
    }
    for (const auto& entry : opts) {
        bool accepted = false;
        for (const char* key : allowed) {
            if (entry.first == key) {
                accepted = true;
            }
        }
        if (!accepted) {
            throw CommandError("ARG");
        }
    }
}

i64 engine::readInt(const Options& opts, const char* key, i64 low, i64 high) {
    auto found = opts.find(key);
    if (found == opts.end()) {
        throw CommandError("ARG");
    }
    i64 value = parseIntStrict(found->second);
    if (value < low || value > high) {
        throw CommandError("RANGE");
    }
    return value;
}

string engine::readChoice(const Options& opts, const char* key,
                          initializer_list<const char*> choices, bool required) {
    auto found = opts.find(key);
    if (found == opts.end()) {
        if (required) {
            throw CommandError("ARG");
        }
        return "";
    }
    for (const char* choice : choices) {
        if (found->second == choice) {
            return found->second;
        }
    }
    throw CommandError("ARG");
}
