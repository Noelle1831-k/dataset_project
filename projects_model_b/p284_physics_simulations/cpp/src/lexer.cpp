#include "common.hpp"
using namespace std;
using namespace engine;

FieldBounds engine::bounds_for(const string &name) {
    if (name == "mass") return FieldBounds{1, 10000};
    if (name == "x") return FieldBounds{-1000000, 1000000};
    if (name == "v") return FieldBounds{-100000, 100000};
    if (name == "q") return FieldBounds{-1000, 1000};
    fail(Status::BadArg, "unknown field");
}

vector<string> engine::body_fields() {
    return {"mass", "x", "v", "q"};
}

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

i64 engine::parse_integer(const string &raw, i64 low, i64 high) {
    if (raw.empty()) fail(Status::BadArg, "integer expected");
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) fail(Status::BadArg, "integer expected");
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i])))
            fail(Status::BadArg, "integer expected");
    }
    errno = 0;
    char *end = nullptr;
    long long value = strtoll(raw.c_str(), &end, 10);
    if (errno != 0 || end == nullptr || *end != '\0' || value < low || value > high)
        fail(Status::BadArg, "integer outside bounds");
    return static_cast<i64>(value);
}

string engine::parse_identifier(const string &raw) {
    if (raw.empty() || raw.size() > 32) fail(Status::BadArg, "invalid identifier");
    for (char ch : raw) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!isalnum(value) && ch != '_') fail(Status::BadArg, "invalid identifier");
    }
    return raw;
}

map<string, string> engine::parse_pairs(const vector<string> &tokens) {
    map<string, string> pairs;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || token.find('=', split + 1) != string::npos)
            fail(Status::Syntax, "assignment expected");
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (key.empty() || value.empty()) fail(Status::Syntax, "empty assignment side");
        if (pairs.count(key) != 0) fail(Status::BadArg, "duplicate key");
        pairs[key] = value;
    }
    return pairs;
}

void engine::select_keys(const map<string, string> &pairs,
                         const vector<string> &allowed, const vector<string> &required) {
    for (const string &key : required) {
        if (pairs.count(key) == 0) fail(Status::BadArg, "missing " + key);
    }
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end())
            fail(Status::BadArg, "unknown " + entry.first);
    }
}

i64 engine::read_scalar(const map<string, string> &pairs, const string &key,
                        i64 low, i64 high, optional<i64> fallback) {
    auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (!fallback.has_value()) fail(Status::BadArg, "missing " + key);
        return *fallback;
    }
    return parse_integer(found->second, low, high);
}

string engine::read_literal(const map<string, string> &pairs, const string &key,
                            const vector<string> &choices, optional<string> fallback) {
    auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (!fallback.has_value()) fail(Status::BadArg, "missing " + key);
        return *fallback;
    }
    if (find(choices.begin(), choices.end(), found->second) == choices.end())
        fail(Status::BadArg, "bad " + key);
    return found->second;
}
