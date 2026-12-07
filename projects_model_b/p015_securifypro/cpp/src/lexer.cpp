#include "common.hpp"

#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

namespace {

bool validKey(const string& key) {
    if (key.empty() || !isalpha(static_cast<unsigned char>(key[0]))) {
        return false;
    }
    for (char character : key) {
        if (!isalpha(static_cast<unsigned char>(character)) && character != '_') {
            return false;
        }
    }
    return true;
}

bool validIdCharacter(char character) {
    unsigned char code = static_cast<unsigned char>(character);
    return isalnum(code) || character == '_' || character == '-';
}

}  // namespace

LineInput engine::tokenizeLine(const string& line) {
    LineInput result{true, "", {}, ""};
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        return result;
    }
    result.command = token;
    while (stream >> token) {
        size_t first = token.find('=');
        size_t last = token.rfind('=');
        if (first == string::npos || first != last || first == 0 || first + 1 == token.size()) {
            result.ok = false;
            result.error = "SYNTAX";
            return result;
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        if (!validKey(key) || result.pairs.count(key) > 0) {
            result.ok = false;
            result.error = "SYNTAX";
            return result;
        }
        result.pairs[key] = value;
    }
    return result;
}

ParseInt engine::parseIntValue(const string& raw) {
    if (raw.empty()) {
        return {false, 0, "TYPE"};
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        return {false, 0, "TYPE"};
    }
    i64 value = 0;
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            return {false, 0, "TYPE"};
        }
        int digit = raw[index] - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return {false, 0, "TYPE"};
        }
        value = value * 10 + digit;
    }
    if (start == 1) {
        value = -value;
    }
    return {true, value, ""};
}

ParseText engine::parseIdValue(const string& raw) {
    if (raw.empty() || raw.size() > 24) {
        return {false, "", "SYNTAX"};
    }
    for (char character : raw) {
        if (!validIdCharacter(character)) {
            return {false, "", "SYNTAX"};
        }
    }
    return {true, raw, ""};
}

ParseInt engine::parseBounded(const KeyMap& pairs, const string& key,
                              i64 low, i64 high, bool has_default, i64 fallback) {
    auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (!has_default) {
            return {false, 0, "ARG"};
        }
        return {true, fallback, ""};
    }
    ParseInt decoded = parseIntValue(found->second);
    if (!decoded.ok) {
        return decoded;
    }
    if (decoded.value < low || decoded.value > high) {
        return {false, 0, "RANGE"};
    }
    return decoded;
}

string engine::rejectUnknown(const KeyMap& pairs, initializer_list<const char*> allowed) {
    for (const auto& item : pairs) {
        bool known = false;
        for (const char* key : allowed) {
            if (item.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "FIELD";
        }
    }
    return "";
}

string engine::requireKeys(const KeyMap& pairs, initializer_list<const char*> required) {
    for (const char* key : required) {
        if (pairs.count(key) == 0) {
            return "ARG";
        }
    }
    return "";
}
