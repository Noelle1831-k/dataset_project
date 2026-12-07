#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

const vector<string> engine::ACTIONS = {"TRIM", "COLOR_BOOST", "STABILIZE",
                                        "REFRAME", "KEEP", "BALANCE"};
const vector<string> engine::SORTS = {"score", "id", "duration"};
const vector<string> engine::METRICS = {"score", "quality", "duration"};
const i64 engine::MAX_JOURNAL = 64;

ParsedLine engine::lex_line(const string &line) {
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        return ParsedLine{};
    }
    ParsedLine parsed;
    parsed.command = token;
    for (char &ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    while (stream >> token) {
        const size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 >= token.size()) {
            throw ProtocolError{"ARG"};
        }
        const string key = token.substr(0, equal);
        if (parsed.pairs.count(key) != 0) {
            throw ProtocolError{"ARG"};
        }
        parsed.pairs[key] = token.substr(equal + 1);
    }
    return parsed;
}

i64 engine::lex_int(const map<string, string> &pairs, const string &key,
                    bool required, i64 fallback) {
    const auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (required) {
            throw ProtocolError{"ARG"};
        }
        return fallback;
    }
    const string &raw = found->second;
    const size_t begin = (!raw.empty() && raw[0] == '+') ? 1 : 0;
    if (begin == raw.size()) {
        throw ProtocolError{"ARG"};
    }
    i64 value = 0;
    for (size_t index = begin; index < raw.size(); ++index) {
        const char ch = raw[index];
        if (ch < '0' || ch > '9') {
            throw ProtocolError{"ARG"};
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            throw ProtocolError{"RANGE"};
        }
    }
    return value;
}

string engine::lex_id(const map<string, string> &pairs) {
    const auto found = pairs.find("id");
    if (found == pairs.end() || found->second.empty() || found->second.size() > 24) {
        throw ProtocolError{"ARG"};
    }
    for (const char ch : found->second) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw ProtocolError{"ARG"};
        }
    }
    return found->second;
}

string engine::lex_enum(const map<string, string> &pairs, const string &key,
                        const vector<string> &allowed, bool required,
                        const string &fallback) {
    const auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (required) {
            throw ProtocolError{"ARG"};
        }
        return fallback;
    }
    string value = found->second;
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        throw ProtocolError{"ARG"};
    }
    return value;
}

i64 engine::require_range(i64 value, i64 low, i64 high) {
    if (value < low || value > high) {
        throw ProtocolError{"RANGE"};
    }
    return value;
}

void engine::reject_keys(const map<string, string> &pairs,
                         const vector<string> &allowed) {
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError{"ARG"};
        }
    }
}
