#include "common.hpp"

#include <sstream>

using namespace std;
using namespace engine;

bool engine::tokenizeLine(const string& line, vector<string>& tokens) {
    tokens.clear();
    istringstream stream(line);
    string part;
    while (stream >> part) {
        if (tokens.size() >= static_cast<size_t>(MAX_TOKENS)) {
            return false;
        }
        if (part.size() > static_cast<size_t>(MAX_TOKEN_LEN)) {
            return false;
        }
        tokens.push_back(part);
    }
    return !tokens.empty();
}

bool engine::parseInteger(const string& raw, i64& value) {
    if (raw.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (index == raw.size()) {
        return false;
    }
    unsigned long long magnitude = 0;
    for (; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            return false;
        }
        unsigned long long digit = static_cast<unsigned long long>(raw[index] - '0');
        if (magnitude > (9223372036854775807ULL - digit) / 10ULL) {
            return false;
        }
        magnitude = magnitude * 10ULL + digit;
    }
    if (!negative) {
        value = static_cast<i64>(magnitude);
        return true;
    }
    if (magnitude > 9223372036854775808ULL) {
        return false;
    }
    value = -static_cast<i64>(magnitude);
    return true;
}

void engine::uppercase(string& token) {
    for (char& ch : token) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
}

string engine::lowercase(const string& token) {
    string result = token;
    for (char& ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool engine::validId(const string& raw) {
    if (raw.empty() || raw.size() > 16) {
        return false;
    }
    for (char ch : raw) {
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

int engine::speciesCode(const string& raw) {
    if (raw == "dragon") return 0;
    if (raw == "unicorn") return 1;
    if (raw == "phoenix") return 2;
    return -1;
}

int engine::skillCode(const string& raw) {
    if (raw == "power") return 0;
    if (raw == "speed") return 1;
    if (raw == "bond") return 2;
    return -1;
}
