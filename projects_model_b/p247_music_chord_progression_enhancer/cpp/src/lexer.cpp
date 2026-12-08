#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (char character : line) {
        if (character == ' ' || character == '\t' || character == '\r' || character == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(character);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

string engine::lex_id(const string &token) {
    if (token.size() < 1 || token.size() > 16) {
        throw CommandError("ERR BAD_ID");
    }
    string normalized = token;
    for (char &character : normalized) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }
        bool valid = (character >= 'A' && character <= 'Z') ||
                     (character >= '0' && character <= '9') || character == '_';
        if (!valid) {
            throw CommandError("ERR BAD_ID");
        }
    }
    return normalized;
}

string engine::lex_root(const string &token) {
    string root = token;
    for (char &character : root) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }
    }
    if (find(ROOTS.begin(), ROOTS.end(), root) == ROOTS.end()) {
        throw CommandError("ERR BAD_ROOT");
    }
    return root;
}

string engine::lex_quality(const string &token) {
    string quality = token;
    for (char &character : quality) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character - 'A' + 'a');
        }
    }
    if (find(QUALITIES.begin(), QUALITIES.end(), quality) == QUALITIES.end()) {
        throw CommandError("ERR BAD_QUALITY");
    }
    return quality;
}

i64 engine::lex_integer(const string &token, i64 low, i64 high, const string &code) {
    if (token.empty()) {
        throw CommandError(code);
    }
    for (char character : token) {
        if (character < '0' || character > '9') {
            throw CommandError(code);
        }
    }
    i64 value = 0;
    for (char character : token) {
        value = value * 10 + static_cast<i64>(character - '0');
        if (value > high + 1000000) {
            throw CommandError(code);
        }
    }
    if (value < low || value > high) {
        throw CommandError(code);
    }
    return value;
}

int engine::lex_beats(const string &token) {
    return static_cast<int>(lex_integer(token, 1, 16, "ERR BAD_BEATS"));
}

Filter engine::lex_filter(const vector<string> &tokens) {
    Filter filter;
    map<string, string> raw;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos) {
            throw CommandError("ERR BAD_FILTER");
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        const vector<string> allowed = {"root", "quality", "min_beats", "max_beats", "sort", "limit"};
        if (value.empty() || find(allowed.begin(), allowed.end(), key) == allowed.end() ||
            raw.count(key) != 0) {
            throw CommandError("ERR BAD_FILTER");
        }
        raw[key] = value;
    }
    if (raw.count("root") != 0) {
        filter.hasRoot = true;
        filter.root = lex_root(raw["root"]);
    }
    if (raw.count("quality") != 0) {
        filter.hasQuality = true;
        filter.quality = lex_quality(raw["quality"]);
    }
    if (raw.count("min_beats") != 0) {
        filter.hasMinBeats = true;
        filter.minBeats = static_cast<int>(lex_integer(raw["min_beats"], 1, 16, "ERR BAD_FILTER"));
    }
    if (raw.count("max_beats") != 0) {
        filter.hasMaxBeats = true;
        filter.maxBeats = static_cast<int>(lex_integer(raw["max_beats"], 1, 16, "ERR BAD_FILTER"));
    }
    if (raw.count("sort") != 0) {
        if (raw["sort"] != "id" && raw["sort"] != "score") {
            throw CommandError("ERR BAD_FILTER");
        }
        filter.sort = raw["sort"];
    }
    if (raw.count("limit") != 0) {
        filter.hasLimit = true;
        filter.limit = static_cast<int>(lex_integer(raw["limit"], 1, 50, "ERR BAD_LIMIT"));
    }
    if (filter.minBeats > filter.maxBeats) {
        throw CommandError("ERR BAD_FILTER");
    }
    return filter;
}
