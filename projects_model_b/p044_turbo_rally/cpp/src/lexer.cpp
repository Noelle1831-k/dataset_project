#include "common.hpp"
using namespace std;
using namespace engine;

string engine::lower_copy(const string &text) {
    string out = text;
    for (char &ch : out) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

vector<string> engine::split_line(const string &line, string &command) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        throw LexError("SYNTAX");
    }
    command = tokens.front();
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return vector<string>(tokens.begin() + 1, tokens.end());
}

Params engine::decode_pairs(const vector<string> &tokens) {
    Params params;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            throw LexError("SYNTAX");
        }
        string key = lower_copy(token.substr(0, at));
        string value = token.substr(at + 1);
        for (char ch : key) {
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
                throw LexError("BAD_KEY");
            }
        }
        if (params.count(key) != 0) {
            throw LexError("SYNTAX");
        }
        params[key] = value;
    }
    return params;
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw LexError("BAD_VALUE");
    }
    size_t at = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        at = 1;
    }
    if (at >= text.size()) {
        throw LexError("BAD_VALUE");
    }
    i64 total = 0;
    for (; at < text.size(); ++at) {
        char ch = text[at];
        if (ch < '0' || ch > '9') {
            throw LexError("BAD_VALUE");
        }
        total = total * 10 + (ch - '0');
        if (total > high + 1) {
            throw LexError("BAD_VALUE");
        }
    }
    total *= sign;
    if (total < low || total > high) {
        throw LexError("BAD_VALUE");
    }
    return total;
}

string engine::decode_id(const string &text) {
    if (text.empty() || text.size() > 12) {
        throw LexError("BAD_VALUE");
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '-' && ch != '_' && ch != '.') {
            throw LexError("BAD_VALUE");
        }
    }
    return text;
}

string engine::decode_name(const string &text) {
    if (text.empty() || text.size() > 24) {
        throw LexError("BAD_VALUE");
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '-' && ch != '_' && ch != '.') {
            throw LexError("BAD_VALUE");
        }
    }
    return text;
}

const string &engine::require_param(const Params &params, const string &key) {
    Params::const_iterator found = params.find(key);
    if (found == params.end()) {
        throw LexError("MISSING_ID");
    }
    return found->second;
}
