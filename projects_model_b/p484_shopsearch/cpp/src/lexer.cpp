#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string parse_word(const string &text, size_t maximum) {
    if (text.empty() || text.size() > maximum) {
        throw ProtocolError("SYNTAX", "bad word token");
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw ProtocolError("SYNTAX", "bad word token");
        }
    }
    return text;
}

i64 parse_int(const string &text, i64 low, i64 high) {
    size_t pos = 0;
    bool negative = false;
    if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) {
        negative = text[pos] == '-';
        ++pos;
    }
    if (pos == text.size()) {
        throw ProtocolError("ARG", "bad integer");
    }
    i64 value = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            throw ProtocolError("ARG", "bad integer");
        }
        int digit = ch - '0';
        if (value > (numeric_limits<i64>::max() - digit) / 10) {
            throw ProtocolError("ARG", "integer overflow");
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ProtocolError("ARG", "integer out of bounds");
    }
    return value;
}

string parse_enum(const string &text, const vector<string> &allowed) {
    string value = text;
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        throw ProtocolError("ARG", "unsupported option");
    }
    return value;
}

pair<string, string> parse_option(const string &token, const vector<string> &allowed) {
    size_t split = token.find('=');
    if (split == string::npos) {
        throw ProtocolError("SYNTAX", "expected key=value");
    }
    string key = token.substr(0, split);
    string value = token.substr(split + 1);
    for (char &ch : key) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (key.empty() || value.empty() ||
        find(allowed.begin(), allowed.end(), key) == allowed.end()) {
        throw ProtocolError("SYNTAX", "unknown option");
    }
    return {key, value};
}
}  // namespace engine
