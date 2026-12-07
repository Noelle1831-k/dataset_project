#include "common.hpp"
using namespace std;
using namespace engine;

Parsed engine::lexParse(const string &line) {
    istringstream stream(line);
    string token;
    Parsed parsed;
    if (!(stream >> parsed.command)) throw ProtoError("ERR SYNTAX");
    for (char &ch : parsed.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    while (stream >> token) {
        const size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size() ||
            token.find('=', split + 1) != string::npos) throw ProtoError("ERR SYNTAX");
        const string key = token.substr(0, split);
        const string value = token.substr(split + 1);
        for (char ch : key) {
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') throw ProtoError("ERR SYNTAX");
        }
        if (parsed.pairs.find(key) != parsed.pairs.end()) throw ProtoError("ERR SYNTAX");
        parsed.pairs[key] = value;
    }
    return parsed;
}

i64 engine::lexDecodeInt(const string &text) {
    if (text.empty() || text.size() > 12) throw ProtoError("ERR RANGE");
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') throw ProtoError("ERR RANGE");
        value = value * 10 + (ch - '0');
    }
    return value;
}

i64 engine::lexRangeInt(const string &text, i64 low, i64 high) {
    const i64 value = lexDecodeInt(text);
    if (value < low || value > high) throw ProtoError("ERR RANGE");
    return value;
}

void engine::lexRequire(const Parsed &parsed, initializer_list<string> required,
                        initializer_list<string> allowed) {
    for (const auto &item : parsed.pairs) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) throw ProtoError("ERR FIELD");
    }
    for (const string &key : required) {
        if (!parsed.has(key)) throw ProtoError("ERR SYNTAX");
    }
}

string engine::lexUser(const string &text) {
    if (text.empty() || text.size() > 16) throw ProtoError("ERR RANGE");
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') throw ProtoError("ERR RANGE");
    }
    return text;
}
