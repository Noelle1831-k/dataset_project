#include "common.hpp"

using namespace std;
using namespace engine;

[[noreturn]] void engine::fail(Status status, const string& code) {
    throw EngineError(status, code);
}

string engine::trim(const string& raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && static_cast<bool>(isspace(static_cast<unsigned char>(raw[begin]))) == true) {
        ++begin;
    }
    while (end > begin && static_cast<bool>(isspace(static_cast<unsigned char>(raw[end - 1]))) == true) {
        --end;
    }
    return raw.substr(begin, end - begin);
}

vector<string> engine::splitLine(const string& line) {
    vector<string> tokens;
    istringstream stream(trim(line));
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) fail(Status::BadArg, "SYNTAX");
    if (tokens.size() > 12) fail(Status::BadArg, "ARG");
    return tokens;
}

map<string, string> engine::parsePairs(const vector<string>& tokens, size_t start) {
    map<string, string> pairs;
    for (size_t i = start; i < tokens.size(); ++i) {
        size_t at = tokens[i].find('=');
        if (at == string::npos) fail(Status::BadArg, "SYNTAX");
        string key = tokens[i].substr(0, at);
        string value = tokens[i].substr(at + 1);
        if (key.empty() || value.empty() || pairs.count(key) != 0) {
            fail(Status::BadArg, "ARG");
        }
        pairs[key] = value;
    }
    return pairs;
}

string engine::word(const string& raw, size_t low, size_t high) {
    if (raw.size() < low || raw.size() > high) fail(Status::BadArg, "ARG");
    for (char ch : raw) {
        bool good = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!good) fail(Status::BadArg, "ARG");
    }
    return raw;
}

i64 engine::parseIntStrict(const string& raw, i64 low, i64 high) {
    size_t at = 0;
    if (at < raw.size() && (raw[at] == '+' || raw[at] == '-')) ++at;
    if (at == raw.size()) fail(Status::BadArg, "TYPE");
    for (size_t i = at; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') fail(Status::BadArg, "TYPE");
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const out_of_range&) {
        fail(Status::BadArg, "RANGE");
    }
    if (value < low || value > high) fail(Status::BadArg, "RANGE");
    return value;
}

string engine::upperAscii(const string& raw) {
    string result = raw;
    for (char& ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

void engine::checkKeys(const map<string, string>& pairs,
                       const vector<string>& required,
                       const vector<string>& optional) {
    set<string> allowed(required.begin(), required.end());
    allowed.insert(optional.begin(), optional.end());
    for (const auto& entry : pairs) {
        if (allowed.count(entry.first) == 0) fail(Status::BadArg, "ARG");
    }
    for (const auto& key : required) {
        if (pairs.count(key) == 0) fail(Status::BadArg, "ARG");
    }
}
