#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::splitPair(const string &token, string &key, string &value) {
    const size_t pos = token.find('=');
    if (pos == string::npos || pos == 0 || pos + 1 >= token.size()) {
        return false;
    }
    if (token.find('=', pos + 1) != string::npos) {
        return false;
    }
    key = token.substr(0, pos);
    value = token.substr(pos + 1);
    for (char &ch : key) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return true;
}

bool engine::decodeInt(const string &raw, i64 &value) {
    if (raw.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        start = 1;
    }
    if (start == raw.size() || raw.size() - start > 15) {
        return false;
    }
    i64 parsed = 0;
    for (size_t index = start; index < raw.size(); ++index) {
        const char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + static_cast<i64>(ch - '0');
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool engine::decodeBounded(const string &raw, i64 low, i64 high, i64 &value) {
    i64 parsed = 0;
    if (!decodeInt(raw, parsed) || parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool engine::validId(const string &raw) {
    if (raw.empty() || raw.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < raw.size(); ++index) {
        const char ch = raw[index];
        const bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (index == 0 && !alpha && !digit) {
            return false;
        }
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::validKey(const string &key) {
    if (key.empty()) {
        return false;
    }
    for (char ch : key) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
