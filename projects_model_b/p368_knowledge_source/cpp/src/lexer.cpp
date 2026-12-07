#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

static bool isTokenChar(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
}

static bool tokenShape(const string& value) {
    if (value.empty()) {
        return false;
    }
    for (char ch : value) {
        if (!isTokenChar(ch)) {
            return false;
        }
    }
    return true;
}

Parsed engine::parseLine(const string& line) {
    Parsed parsed;
    size_t begin = 0;
    while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    size_t finish = line.size();
    while (finish > begin && isspace(static_cast<unsigned char>(line[finish - 1]))) {
        finish -= 1;
    }
    if (begin == finish) {
        return parsed;
    }
    vector<string> parts;
    size_t cursor = begin;
    while (cursor < finish) {
        while (cursor < finish && isspace(static_cast<unsigned char>(line[cursor]))) {
            cursor += 1;
        }
        size_t start = cursor;
        while (cursor < finish && !isspace(static_cast<unsigned char>(line[cursor]))) {
            cursor += 1;
        }
        if (start < cursor) {
            parts.push_back(line.substr(start, cursor - start));
        }
    }
    if (parts.empty() || !tokenShape(parts[0])) {
        parsed.error = "SYNTAX";
        return parsed;
    }
    parsed.verb = parts[0];
    for (char& ch : parsed.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); index += 1) {
        size_t equal = parts[index].find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == parts[index].size()) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        string key = parts[index].substr(0, equal);
        string value = parts[index].substr(equal + 1);
        if (!tokenShape(key) || !tokenShape(value)) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (parsed.fields.count(key) != 0) {
            parsed.error = "ARG";
            return parsed;
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

i64 engine::decodeInt(const string& raw, i64 low, i64 high) {
    if (raw.empty()) {
        throw Error{"SYNTAX"};
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == raw.size()) {
        throw Error{"SYNTAX"};
    }
    i64 value = 0;
    for (; index < raw.size(); index += 1) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            throw Error{"SYNTAX"};
        }
        int digit = raw[index] - '0';
        if (value > high / 10 || (value == high / 10 && digit > high % 10)) {
            throw Error{"DOMAIN"};
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Error{"DOMAIN"};
    }
    return value;
}

string engine::decodeId(const string& raw) {
    if (!tokenShape(raw) || raw.size() > 12) {
        throw Error{"SYNTAX"};
    }
    string ident = raw;
    for (char& ch : ident) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return ident;
}

vector<string> engine::requireKeys(const Parsed& parsed, initializer_list<string> names) {
    if (parsed.fields.size() != names.size()) {
        throw Error{"ARG"};
    }
    for (const string& name : names) {
        if (parsed.fields.count(name) == 0) {
            throw Error{"ARG"};
        }
    }
    vector<string> values;
    for (const string& name : names) {
        values.push_back(parsed.fields.at(name));
    }
    return values;
}

void engine::optionalKeys(const Parsed& parsed, initializer_list<string> names) {
    for (const auto& entry : parsed.fields) {
        bool allowed = false;
        for (const string& name : names) {
            if (entry.first == name) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            throw Error{"ARG"};
        }
    }
}
