#include "common.hpp"

using namespace std;

namespace engine {

[[noreturn]] void fail(const string &code, const string &detail) {
    throw CliError(code, detail);
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

static bool identChar(char value) {
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z') ||
           (value >= '0' && value <= '9') || value == '_' || value == '.' ||
           value == ':' || value == '-';
}

string parseIdent(const string &token) {
    bool valid = !token.empty() && token.size() <= 24;
    for (char value : token) {
        if (!identChar(value)) {
            valid = false;
        }
    }
    if (!valid) {
        fail("ID", token);
    }
    return token;
}

i64 parseUnsigned(const string &token, i64 low, i64 high, const string &name) {
    bool digits = !token.empty();
    for (char value : token) {
        if (value < '0' || value > '9') {
            digits = false;
        }
    }
    if (!digits) {
        fail("ARGS", name + "=" + token);
    }
    size_t first = token.find_first_not_of('0');
    string canonical = first == string::npos ? "0" : token.substr(first);
    if (canonical.size() > 5) {
        fail("RANGE", name + "=" + canonical);
    }
    i64 value = static_cast<i64>(stoll(canonical));
    if (value < low || value > high) {
        fail("RANGE", name + "=" + canonical);
    }
    return value;
}

vector<string> parseDeps(const string &token) {
    if (token == "-") {
        return {};
    }
    vector<string> parts;
    size_t start = 0;
    while (start <= token.size()) {
        size_t comma = token.find(',', start);
        string part = token.substr(start, comma == string::npos
                                           ? string::npos : comma - start);
        if (part.empty()) {
            fail("ARGS", "deps=" + token);
        }
        parts.push_back(part);
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (parts.empty()) {
        fail("ARGS", "deps=" + token);
    }
    set<string> seen;
    vector<string> result;
    for (const string &part : parts) {
        string ident = parseIdent(part);
        if (!seen.insert(ident).second) {
            fail("DUP_DEP", ident);
        }
        result.push_back(ident);
    }
    return result;
}

map<string, string> parseOptions(const vector<string> &tokens,
                                 const vector<string> &allowed) {
    map<string, string> options;
    for (const string &token : tokens) {
        size_t marker = token.find('=');
        if (marker == string::npos) {
            fail("ARGS", "option=" + token);
        }
        string key = token.substr(0, marker);
        string value = token.substr(marker + 1);
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            fail("OPT", key);
        }
        if (options.find(key) != options.end()) {
            fail("DUP_OPT", key);
        }
        if (value.empty()) {
            fail("ARGS", key + "=");
        }
        options[key] = value;
    }
    return options;
}

bool hasOption(const map<string, string> &options, const string &key) {
    return options.find(key) != options.end();
}
}  // namespace engine
