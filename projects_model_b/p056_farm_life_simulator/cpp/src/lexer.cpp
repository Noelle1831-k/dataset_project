#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool isSpace(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

char upperChar(char ch) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
}

}  // namespace

bool engine::lex_split(const string &line, string &command, vector<string> &tokens) {
    vector<string> parts;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpace(line[index])) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !isSpace(line[index])) {
            index += 1;
        }
        if (index > start) {
            parts.push_back(line.substr(start, index - start));
        }
    }
    if (parts.empty()) {
        return false;
    }
    if (static_cast<int>(parts.size()) > MAX_TOKENS + 1) {
        throw Fault{"ERR BAD_TOKEN"};
    }
    command = parts[0];
    for (char &ch : command) {
        ch = upperChar(ch);
    }
    tokens.assign(parts.begin() + 1, parts.end());
    return true;
}

void engine::lex_pairs(const vector<string> &tokens, map<string, string> &pairs) {
    pairs.clear();
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos) {
            throw Fault{"ERR BAD_TOKEN"};
        }
        string key = token.substr(0, at);
        string raw = token.substr(at + 1);
        if (key.empty() || static_cast<int>(key.size()) > MAX_KEY) {
            throw Fault{"ERR BAD_TOKEN"};
        }
        if (pairs.count(key) > 0) {
            throw Fault{"ERR DUP_KEY"};
        }
        if (raw.empty() || static_cast<int>(raw.size()) > MAX_RAW) {
            throw Fault{"ERR BAD_VALUE"};
        }
        pairs[key] = raw;
    }
}

const string *engine::lex_find(const map<string, string> &pairs, const string &key) {
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        return nullptr;
    }
    return &it->second;
}

i64 engine::lex_int(const map<string, string> &pairs, const string &key, i64 low, i64 high) {
    const string *raw = lex_find(pairs, key);
    if (raw == nullptr) {
        throw Fault{"ERR MISSING_ARG"};
    }
    size_t pos = 0;
    bool negative = false;
    if (pos < raw->size() && (*raw)[pos] == '-') {
        negative = true;
        pos += 1;
    }
    if (pos >= raw->size()) {
        throw Fault{"ERR BAD_TYPE"};
    }
    i64 value = 0;
    for (; pos < raw->size(); pos += 1) {
        char ch = (*raw)[pos];
        if (std::isdigit(static_cast<unsigned char>(ch)) == 0) {
            throw Fault{"ERR BAD_TYPE"};
        }
        if (value > 1000000000000LL) {
            throw Fault{"ERR RANGE"};
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Fault{"ERR RANGE"};
    }
    return value;
}

i64 engine::lex_optional(const map<string, string> &pairs, const string &key,
                         i64 fallback, i64 low, i64 high) {
    if (pairs.count(key) == 0) {
        return fallback;
    }
    return lex_int(pairs, key, low, high);
}

string engine::lex_word(const map<string, string> &pairs, const string &key,
                        const vector<string> &allowed, const char *unknownCode) {
    const string *raw = lex_find(pairs, key);
    if (raw == nullptr) {
        throw Fault{"ERR MISSING_ARG"};
    }
    string word;
    for (char ch : *raw) {
        if (std::isalpha(static_cast<unsigned char>(ch)) == 0) {
            throw Fault{"ERR BAD_TYPE"};
        }
        word.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    if (!word.empty() && std::find(allowed.begin(), allowed.end(), word) != allowed.end()) {
        return word;
    }
    throw Fault{unknownCode};
}
