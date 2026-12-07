#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &raw) {
    istringstream stream(raw);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 engine::parseInteger(const string &text) {
    if (text.empty()) {
        throw ProtocolError("SYNTAX");
    }
    size_t index = text[0] == '-' ? 1U : 0U;
    if (index == text.size()) {
        throw ProtocolError("SYNTAX");
    }
    for (; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            throw ProtocolError("SYNTAX");
        }
    }
    try {
        return stoll(text);
    } catch (const out_of_range &) {
        throw ProtocolError("RANGE");
    }
}

Values engine::parseKv(const vector<string> &tokens,
                       const vector<string> &allowed,
                       const vector<string> &required) {
    Values values;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (values.count(key) != 0 ||
            find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            throw ProtocolError("SYNTAX");
        }
        values[key] = value;
    }
    for (const string &key : required) {
        if (values.count(key) == 0) {
            throw ProtocolError("SYNTAX");
        }
    }
    return values;
}

i64 engine::intField(const Values &values, const string &key,
                     optional<i64> fallback, optional<i64> low,
                     optional<i64> high) {
    auto found = values.find(key);
    if (found == values.end()) {
        if (!fallback.has_value()) {
            throw ProtocolError("SYNTAX");
        }
        return *fallback;
    }
    i64 number = parseInteger(found->second);
    if ((low.has_value() && number < *low) ||
        (high.has_value() && number > *high)) {
        throw ProtocolError("RANGE");
    }
    return number;
}

bool engine::validId(const string &text) {
    if (text.empty() || text.size() > 20) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

string engine::requireId(const string &text) {
    if (!validId(text)) {
        throw ProtocolError("SYNTAX");
    }
    return text;
}
