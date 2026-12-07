#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace engine {

namespace {

bool isSpaceChar(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

bool isAlnumChar(char ch) {
    return std::isalnum(static_cast<unsigned char>(ch)) != 0;
}

}  // namespace

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    size_t at = 0;
    while (at < line.size()) {
        while (at < line.size() && isSpaceChar(line[at])) {
            ++at;
        }
        if (at >= line.size()) {
            break;
        }
        size_t start = at;
        while (at < line.size() && !isSpaceChar(line[at])) {
            ++at;
        }
        tokens.push_back(line.substr(start, at - start));
    }
    return tokens;
}

bool isId(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!isAlnumChar(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parseTokens(const vector<string> &tokens, map<string, string> &out) {
    out.clear();
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos) {
            return false;
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (key.empty() || value.empty() || out.count(key) > 0) {
            return false;
        }
        out[key] = value;
    }
    return true;
}

bool toInt(const string &text, i64 low, i64 high, i64 &value) {
    value = 0;
    if (text.empty() || text.size() > 12) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start >= text.size()) {
        return false;
    }
    i64 total = 0;
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
    }
    if (text[0] == '-') {
        total = -total;
    }
    if (total < low || total > high) {
        return false;
    }
    value = total;
    return true;
}

bool hasExactKeys(const map<string, string> &kv,
                  initializer_list<const char *> keys) {
    if (kv.size() != keys.size()) {
        return false;
    }
    for (const char *key : keys) {
        if (kv.count(key) == 0) {
            return false;
        }
    }
    return true;
}

bool hasOnlyKeys(const map<string, string> &kv,
                 initializer_list<const char *> keys) {
    for (const auto &pair : kv) {
        bool found = false;
        for (const char *key : keys) {
            if (pair.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
