#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::splitWords(const string &line) {
    vector<string> words;
    size_t at = 0;
    while (at < line.size()) {
        while (at < line.size() &&
               isspace(static_cast<unsigned char>(line[at]))) {
            ++at;
        }
        if (at >= line.size()) {
            break;
        }
        size_t start = at;
        while (at < line.size() &&
               !isspace(static_cast<unsigned char>(line[at]))) {
            ++at;
        }
        words.push_back(line.substr(start, at - start));
    }
    return words;
}

bool engine::parsePairs(const vector<string> &words,
                map<string, string> &pairs) {
    for (const string &word : words) {
        size_t at = word.find('=');
        if (at == string::npos) {
            return false;
        }
        string key = word.substr(0, at);
        string value = word.substr(at + 1);
        if (key.empty() || value.empty()) {
            return false;
        }
        if (pairs.find(key) != pairs.end()) {
            return false;
        }
        pairs[key] = value;
    }
    return true;
}

bool engine::unknownKeys(const map<string, string> &pairs,
                 const vector<string> &allowed) {
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) ==
            allowed.end()) {
            return true;
        }
    }
    return false;
}

bool engine::parseUint(const string &text, i64 &value) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    i64 total = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
    }
    value = total;
    return true;
}

bool engine::decodeUint(const map<string, string> &pairs, const string &key,
                i64 low, i64 high, i64 &value) {
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        return false;
    }
    i64 parsed = 0;
    if (!parseUint(it->second, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}
