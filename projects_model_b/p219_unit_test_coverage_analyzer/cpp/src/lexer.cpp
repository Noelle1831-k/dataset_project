#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lex_is_ident(const string &token) {
    if (token.empty() || token.size() > LEX_MAX_ID) {
        return false;
    }
    for (char ch : token) {
        const bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

i64 engine::lex_integer(const string &token) {
    if (token.empty() || token.size() > 19) {
        throw ProtocolError("BAD_NUMBER");
    }
    const size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size()) {
        throw ProtocolError("BAD_NUMBER");
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (token[index] < '0' || token[index] > '9') {
            throw ProtocolError("BAD_NUMBER");
        }
    }
    try {
        return static_cast<i64>(stoll(token));
    } catch (const exception &) {
        throw ProtocolError("BAD_NUMBER");
    }
}

i64 engine::lex_positive(const string &token) {
    const i64 value = lex_integer(token);
    if (value <= 0) {
        throw ProtocolError("RANGE");
    }
    return value;
}

i64 engine::lex_nonnegative(const string &token) {
    const i64 value = lex_integer(token);
    if (value < 0) {
        throw ProtocolError("RANGE");
    }
    return value;
}

pair<string, string> engine::lex_key_value(const string &token) {
    const size_t pos = token.find('=');
    if (pos == string::npos || token.find('=', pos + 1) != string::npos || pos == 0 ||
        pos + 1 == token.size()) {
        throw ProtocolError("SYNTAX");
    }
    return {token.substr(0, pos), token.substr(pos + 1)};
}

string engine::lex_path(const string &token) {
    if (token.empty() || token.size() > LEX_MAX_TOKEN) {
        throw ProtocolError("SYNTAX");
    }
    for (char ch : token) {
        if (ch < 33 || ch == 127) {
            throw ProtocolError("SYNTAX");
        }
    }
    return token;
}
