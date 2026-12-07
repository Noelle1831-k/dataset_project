#include "common.hpp"
using namespace std;
using namespace engine;

static bool wordChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
        || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

vector<string> engine::tokenizeLine(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::validToken(const string &value, size_t limit) {
    if (value.empty() || value.size() > limit) return false;
    for (char ch : value) {
        if (!wordChar(ch)) return false;
    }
    return true;
}

string engine::normalizeCode(const string &value) {
    if (!validToken(value, 32)) throw ProtocolError("ARG");
    string result = value;
    for (char &ch : result) ch = static_cast<char>(toupper(ch));
    return result;
}

string engine::normalizeRep(const string &value) {
    if (!validToken(value, 24)) throw ProtocolError("ARG");
    string result = value;
    for (char &ch : result) ch = static_cast<char>(tolower(ch));
    return result;
}

i64 engine::parseIntToken(const string &raw) {
    if (raw.empty()) throw ProtocolError("ARG");
    size_t index = 0;
    i64 sign = 1;
    if (raw[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index == raw.size()) throw ProtocolError("ARG");
    i64 total = 0;
    for (; index < raw.size(); ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') throw ProtocolError("ARG");
        total = total * 10 + (ch - '0');
        if (total > 1000000000000LL) throw ProtocolError("RANGE");
    }
    return sign * total;
}

i64 engine::parseIntArg(const string &raw, i64 low, i64 high) {
    i64 value = parseIntToken(raw);
    if (value < low || value > high) throw ProtocolError("RANGE");
    return value;
}

PairTable engine::parsePairs(const vector<string> &tokens,
                             const vector<string> &allowed) {
    PairTable table;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == token.size()
            || token.find('=', equals + 1) != string::npos) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, equals);
        for (char &ch : key) ch = static_cast<char>(tolower(ch));
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            throw ProtocolError("SYNTAX");
        }
        if (table.values.count(key) != 0) throw ProtocolError("SYNTAX");
        table.values[key] = token.substr(equals + 1);
    }
    return table;
}

bool PairTable::has(const string &key) const {
    return values.count(key) != 0;
}

string PairTable::get(const string &key, const string &fallback) const {
    auto found = values.find(key);
    return found == values.end() ? fallback : found->second;
}
