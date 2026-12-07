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

Args engine::decode_args(const vector<string> &tokens) {
    Args args;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) {
            throw LexError("ARG");
        }
        string key = token.substr(0, at);
        if (args.count(key) != 0) {
            throw LexError("ARG");
        }
        args[key] = token.substr(at + 1);
    }
    return args;
}

void engine::require_keys(const Args &args, const set<string> &allowed,
                          const vector<string> &required) {
    for (const auto &entry : args) {
        if (allowed.count(entry.first) == 0) {
            throw LexError("ARG");
        }
    }
    for (const string &key : required) {
        if (args.count(key) == 0) {
            throw LexError("MISSING");
        }
    }
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
    if (text.empty() || text.size() > 18) {
        throw LexError("RANGE");
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        throw LexError("RANGE");
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            throw LexError("RANGE");
        }
    }
    i64 value = stoll(text);
    if (value < low || value > high) {
        throw LexError("RANGE");
    }
    return value;
}

string engine::decode_name(const string &text) {
    if (text.empty() || text.size() > 32) {
        throw LexError("NAME");
    }
    if (text[0] < 'a' || text[0] > 'z') {
        throw LexError("NAME");
    }
    for (char ch : text) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
                  ch == '_' || ch == '-';
        if (!ok) {
            throw LexError("NAME");
        }
    }
    return text;
}

string engine::decode_enum(const string &text, const vector<string> &choices) {
    for (const string &choice : choices) {
        if (text == choice) {
            return text;
        }
    }
    throw LexError("ARG");
}

string engine::to_upper(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}
