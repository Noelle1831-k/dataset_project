#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

ParsedLine lex_tokenize(const string &line) {
    istringstream stream(line);
    ParsedLine parsed;
    if (!(stream >> parsed.command)) {
        throw EngineError("EMPTY");
    }
    string token;
    while (stream >> token) {
        parsed.tokens.push_back(token);
    }
    return parsed;
}

Pairs lex_pairs(const vector<string> &tokens) {
    Pairs pairs;
    for (const string &token : tokens) {
        const size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || token.find('=', equals + 1) != string::npos) {
            throw EngineError("SYNTAX");
        }
        const string key = token.substr(0, equals);
        const string value = token.substr(equals + 1);
        if (value.empty() || pairs.count(key) != 0) {
            throw EngineError("SYNTAX");
        }
        pairs.emplace(key, value);
    }
    return pairs;
}

i64 lex_int(const Pairs &pairs, const string &key, i64 minimum,
            i64 maximum, bool required, i64 fallback) {
    const auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (required) {
            throw EngineError("SYNTAX");
        }
        return fallback;
    }
    const string &text = found->second;
    i64 value = 0;
    for (char character : text) {
        if (!isdigit(static_cast<unsigned char>(character))) {
            throw EngineError("BOUNDS");
        }
        value = value * 10 + (character - '0');
        if (value > maximum) {
            throw EngineError("BOUNDS");
        }
    }
    if (value < minimum) {
        throw EngineError("BOUNDS");
    }
    return value;
}

string lex_id(const Pairs &pairs, const string &key, bool required,
              const string &fallback) {
    const auto found = pairs.find(key);
    if (found == pairs.end()) {
        if (required) {
            throw EngineError("SYNTAX");
        }
        return fallback;
    }
    const string &value = found->second;
    if (value.size() < 1 || value.size() > 32) {
        throw EngineError("BOUNDS");
    }
    for (char character : value) {
        const bool extra = character == '_' || character == '.' ||
                           character == ':' || character == '-';
        if (!isalnum(static_cast<unsigned char>(character)) && !extra) {
            throw EngineError("BOUNDS");
        }
    }
    return value;
}

i64 lex_status(const Pairs &pairs, i64 fallback) {
    const auto found = pairs.find("status");
    if (found == pairs.end()) {
        return fallback;
    }
    if (found->second == "open") {
        return OPEN;
    }
    if (found->second == "closed") {
        return CLOSED;
    }
    throw EngineError("BOUNDS");
}

void lex_reject_extra(const Pairs &pairs, const vector<string> &allowed) {
    for (const auto &item : pairs) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            throw EngineError("SYNTAX");
        }
    }
}

}  // namespace engine
