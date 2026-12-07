#include "common.hpp"
using namespace std;
using namespace engine;

bool Pairs::has(const string &key) const {
    for (const auto &item : items) {
        if (item.first == key) {
            return true;
        }
    }
    return false;
}

const string *Pairs::find(const string &key) const {
    for (const auto &item : items) {
        if (item.first == key) {
            return &item.second;
        }
    }
    return nullptr;
}

size_t Pairs::size() const {
    return items.size();
}

vector<string> engine::splitTokens(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        const size_t begin = index;
        while (index < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index > begin) {
            tokens.push_back(line.substr(begin, index - begin));
        }
    }
    return tokens;
}

bool engine::parsePairs(const vector<string> &tokens, Pairs &pairs) {
    pairs.items.clear();
    for (const string &token : tokens) {
        const size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 >= token.size()) {
            return false;
        }
        const string key = token.substr(0, equal);
        const string value = token.substr(equal + 1);
        if (pairs.has(key)) {
            return false;
        }
        pairs.items.emplace_back(key, value);
    }
    return true;
}

bool engine::parseUint(const string &text, i64 &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    value = 0;
    for (const char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > MAX_NUMBER) {
            return false;
        }
    }
    return true;
}

bool engine::validToken(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (const char ch : text) {
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}
