#include "common.hpp"

using namespace std;

namespace engine {

bool parseInteger(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    i64 parsed = 0;
    const char *begin = text.data();
    const char *end = begin + text.size();
    auto result = from_chars(begin, end, parsed);
    if (result.ec != errc() || result.ptr != end) {
        return false;
    }
    value = parsed;
    return true;
}

bool validId(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (const char ch : text) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (!isalnum(code) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validKey(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (const char ch : text) {
        if (!islower(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

const string *findValue(const vector<Pair> &pairs, const string &key) {
    for (const auto &pair : pairs) {
        if (pair.key == key) {
            return &pair.value;
        }
    }
    return nullptr;
}

bool exactKeys(const vector<Pair> &pairs, initializer_list<const char *> keys) {
    if (pairs.size() != keys.size()) {
        return false;
    }
    for (const auto &pair : pairs) {
        bool seen = false;
        for (const char *key : keys) {
            if (pair.key == key) {
                seen = true;
            }
        }
        if (!seen) {
            return false;
        }
    }
    return true;
}

bool subsetKeys(const vector<Pair> &pairs, initializer_list<const char *> keys) {
    for (const auto &pair : pairs) {
        bool seen = false;
        for (const char *key : keys) {
            if (pair.key == key) {
                seen = true;
            }
        }
        if (!seen) {
            return false;
        }
    }
    return true;
}

Status parseLine(const string &line, ParsedLine &out) {
    out = ParsedLine{};
    istringstream stream(line);
    vector<string> words;
    string word;
    while (stream >> word) {
        words.push_back(word);
    }
    if (words.empty()) {
        return Status::Ok;
    }
    out.command = words.front();
    for (char &ch : out.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < words.size(); ++index) {
        const string &item = words[index];
        const size_t first = item.find('=');
        const size_t last = item.rfind('=');
        if (first == string::npos || first != last || first == 0 || first + 1 >= item.size()) {
            return Status::BadArg;
        }
        string key = item.substr(0, first);
        string value = item.substr(first + 1);
        if (!validKey(key) || findValue(out.pairs, key) != nullptr) {
            return Status::BadArg;
        }
        out.pairs.push_back(Pair{key, value});
    }
    return Status::Ok;
}

} // namespace engine
