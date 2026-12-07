#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::valid_identifier(const string &value) {
    if (value.empty() || value.size() > 32) {
        return false;
    }
    for (char ch : value) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

i64 engine::parse_int(const string &token) {
    if (token.empty()) {
        throw ProtocolError("BAD_INT");
    }
    size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size()) {
        throw ProtocolError("BAD_INT");
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw ProtocolError("BAD_INT");
        }
    }
    try {
        return stoll(token);
    } catch (const exception &) {
        throw ProtocolError("BAD_INT");
    }
}

i64 engine::parse_int(const string &token, i64 low, i64 high) {
    i64 value = parse_int(token);
    if (value < low || value > high) {
        throw ProtocolError("BAD_INT");
    }
    return value;
}

map<string, string> engine::parse_key_values(const vector<string> &tokens) {
    map<string, string> fields;
    for (const string &token : tokens) {
        size_t first = token.find('=');
        size_t last = token.rfind('=');
        if (first == string::npos || first != last) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        if (key.empty() || value.empty() || fields.count(key) != 0) {
            throw ProtocolError("BAD_FIELD");
        }
        fields[key] = value;
    }
    return fields;
}

void engine::ensure_arity(size_t count, size_t minimum, size_t maximum) {
    if (count < minimum || count > maximum) {
        throw ProtocolError("SYNTAX");
    }
}
