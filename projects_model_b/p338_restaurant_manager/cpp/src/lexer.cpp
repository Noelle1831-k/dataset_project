#include "common.hpp"
using namespace std;
namespace engine {
namespace lex {
Tokens tokenize(const string &line) {
    istringstream stream(line);
    Tokens tokens;
    string token;
    while (stream >> token) {
        if (token.size() > 63 || tokens.size() >= 12) throw Error("SYNTAX");
        tokens.push_back(token);
    }
    return tokens;
}

Pairs parsePairs(const Tokens &tokens) {
    Pairs pairs;
    for (const string &token : tokens) {
        size_t pos = token.find('=');
        if (pos == string::npos || pos == 0 || pos + 1 == token.size() ||
            token.find('=', pos + 1) != string::npos) throw Error("SYNTAX");
        string key = token.substr(0, pos);
        if (pairs.count(key)) throw Error("SYNTAX");
        pairs[key] = token.substr(pos + 1);
    }
    return pairs;
}

void onlyKeys(const Pairs &pairs, initializer_list<const char *> allowed) {
    size_t count = 0;
    for (const auto &entry : pairs) {
        bool found = false;
        for (const char *key : allowed) found = found || entry.first == key;
        if (!found) throw Error("SYNTAX");
        ++count;
    }
    if (count != allowed.size()) throw Error("SYNTAX");
}

i64 parseInteger(const string &value) {
    if (value.empty()) throw Error("BAD_ARG");
    size_t pos = (value[0] == '+' || value[0] == '-') ? 1 : 0;
    bool negative = value[0] == '-';
    if (pos == value.size()) throw Error("BAD_ARG");
    const i64 limit = 4611686018427387904LL;
    i64 number = 0;
    for (; pos < value.size(); ++pos) {
        if (value[pos] < '0' || value[pos] > '9') throw Error("BAD_ARG");
        i64 digit = value[pos] - '0';
        if (number > (limit - digit) / 10) throw Error("RANGE");
        number = number * 10 + digit;
    }
    return negative ? -number : number;
}

i64 bounded(const Pairs &pairs, const string &key, i64 low, i64 high) {
    auto found = pairs.find(key);
    if (found == pairs.end()) throw Error("SYNTAX");
    i64 value = parseInteger(found->second);
    if (value < low || value > high) throw Error("RANGE");
    return value;
}
} // namespace lex
} // namespace engine
