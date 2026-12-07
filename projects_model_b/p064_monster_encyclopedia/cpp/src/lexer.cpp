#include "common.hpp"
using namespace std;
using namespace engine;

bool Parsed::has(const string &key) const {
    for (const auto &pair : pairs) {
        if (pair.key == key) return true;
    }
    return false;
}

const string &Parsed::get(const string &key) const {
    for (const auto &pair : pairs) {
        if (pair.key == key) return pair.value;
    }
    throw BadArg{};
}

i64 engine::decodeInt(const string &text) {
    if (text.empty()) throw BadArg{};
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw BadArg{};
    }
    i64 value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > 999999) throw BadArg{};
    }
    return value;
}

Parsed engine::parseLine(const string &line) {
    vector<string> tokens;
    istringstream input(line);
    string token;
    while (input >> token) tokens.push_back(token);
    Parsed parsed;
    if (tokens.empty()) return parsed;
    parsed.verb = tokens[0];
    for (char &ch : parsed.verb) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t i = 1; i < tokens.size(); ++i) {
        size_t at = tokens[i].find('=');
        if (at == string::npos || at == 0 || at + 1 == tokens[i].size()) throw BadArg{};
        Pair pair{tokens[i].substr(0, at), tokens[i].substr(at + 1)};
        if (parsed.has(pair.key)) throw BadArg{};
        parsed.pairs.push_back(pair);
    }
    return parsed;
}

void engine::exactShape(const Parsed &parsed, initializer_list<const char *> keys) {
    if (parsed.pairs.size() != keys.size()) throw BadArg{};
    for (const char *key : keys) {
        if (!parsed.has(key)) throw BadArg{};
    }
}
