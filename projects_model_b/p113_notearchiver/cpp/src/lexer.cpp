#include "common.hpp"

using namespace std;
using namespace engine;

bool Request::has(const string &key) const {
    return find(key) != nullptr;
}

const string *Request::find(const string &key) const {
    for (size_t i = 0; i < pairs.size(); ++i) {
        if (pairs[i].first == key) {
            return &pairs[i].second;
        }
    }
    return nullptr;
}

bool engine::valid_ident(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        const char ch = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
        const bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')
                        || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size()) {
            const char ch = line[index];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                break;
            }
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        string token;
        while (index < line.size()) {
            const char ch = line[index];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            token.push_back(ch);
            ++index;
        }
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::decode_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        start = 1;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    const i64 value = static_cast<i64>(strtoll(text.c_str(), nullptr, 10));
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::decode_tags(const string &text, vector<string> &out) {
    if (text.empty()) {
        return false;
    }
    vector<string> raw;
    string current;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == ',') {
            raw.push_back(current);
            current.clear();
            continue;
        }
        current.push_back(text[i]);
    }
    raw.push_back(current);
    if (static_cast<int>(raw.size()) > kMaxTags) {
        return false;
    }
    vector<string> tags;
    for (size_t i = 0; i < raw.size(); ++i) {
        if (raw[i].empty() || raw[i].size() > 16 || !valid_ident(raw[i])) {
            return false;
        }
        if (find(tags.begin(), tags.end(), raw[i]) == tags.end()) {
            tags.push_back(raw[i]);
        }
    }
    out = tags;
    return true;
}

bool engine::parse_line(const string &line, Request &request, string &error) {
    const vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        error = "ERR CMD";
        return false;
    }
    string verb = tokens[0];
    for (size_t i = 0; i < verb.size(); ++i) {
        verb[i] = static_cast<char>(toupper(static_cast<unsigned char>(verb[i])));
    }
    if (!valid_ident(verb)) {
        error = "ERR CMD";
        return false;
    }
    Request parsed;
    parsed.verb = verb;
    for (size_t i = 1; i < tokens.size(); ++i) {
        const size_t cut = tokens[i].find('=');
        if (cut == string::npos) {
            error = "ERR ARG";
            return false;
        }
        string key = tokens[i].substr(0, cut);
        for (size_t j = 0; j < key.size(); ++j) {
            key[j] = static_cast<char>(tolower(static_cast<unsigned char>(key[j])));
        }
        if (!valid_ident(key) || parsed.has(key)) {
            error = "ERR KEY";
            return false;
        }
        parsed.pairs.push_back(make_pair(key, tokens[i].substr(cut + 1)));
    }
    request = parsed;
    return true;
}
