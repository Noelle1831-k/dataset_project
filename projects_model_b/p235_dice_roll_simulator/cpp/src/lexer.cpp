#include "common.hpp"

using namespace std;

namespace engine {

static bool isAsciiLetter(unsigned char code) {
    return (code >= 'a' && code <= 'z') || (code >= 'A' && code <= 'Z');
}

Command tokenize(const string &line, Status &status) {
    Command command;
    status = Status::Ok;
    istringstream stream(line);
    string word;
    if (!(stream >> word)) {
        status = Status::BadSyntax;
        return command;
    }
    for (size_t i = 0; i < word.size(); ++i) {
        word[i] = static_cast<char>(toupper(static_cast<unsigned char>(word[i])));
    }
    command.name = word;
    map<string, bool> seen;
    while (stream >> word) {
        const size_t eq = word.find('=');
        if (eq == string::npos || word.find('=', eq + 1) != string::npos) {
            status = Status::BadSyntax;
            return command;
        }
        string key = word.substr(0, eq);
        const string raw = word.substr(eq + 1);
        if (key.empty() || raw.empty() || key.size() > 24) {
            status = Status::BadSyntax;
            return command;
        }
        for (size_t i = 0; i < key.size(); ++i) {
            if (!isAsciiLetter(static_cast<unsigned char>(key[i]))) {
                status = Status::BadSyntax;
                return command;
            }
            key[i] = static_cast<char>(tolower(static_cast<unsigned char>(key[i])));
        }
        if (seen.count(key) > 0) {
            status = Status::BadArg;
            return command;
        }
        seen[key] = true;
        command.args.push_back(Token{key, raw});
    }
    return command;
}

bool decodeUint(const string &raw, i64 lo, i64 hi, i64 &out, Status &status) {
    status = Status::Ok;
    if (raw.empty()) {
        status = Status::BadSyntax;
        return false;
    }
    i64 value = 0;
    for (size_t i = 0; i < raw.size(); ++i) {
        const char ch = raw[i];
        if (ch < '0' || ch > '9') {
            status = Status::BadSyntax;
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > hi) {
            status = Status::Range;
            return false;
        }
    }
    if (value < lo) {
        status = Status::Range;
        return false;
    }
    out = value;
    return true;
}

bool collect(const vector<Token> &args, const map<string, pair<i64, i64>> &spec,
             const map<string, i64> &defaults, map<string, i64> &values, Status &status) {
    values = defaults;
    for (size_t i = 0; i < args.size(); ++i) {
        const Token &token = args[i];
        map<string, pair<i64, i64>>::const_iterator found = spec.find(token.key);
        if (found == spec.end()) {
            status = Status::BadArg;
            return false;
        }
        i64 decoded = 0;
        if (!decodeUint(token.raw, found->second.first, found->second.second, decoded, status)) {
            return false;
        }
        values[token.key] = decoded;
    }
    status = Status::Ok;
    return true;
}

bool rejectKeys(const vector<Token> &args, const vector<string> &allowed, Status &status) {
    for (size_t i = 0; i < args.size(); ++i) {
        bool matched = false;
        for (size_t j = 0; j < allowed.size(); ++j) {
            if (allowed[j] == args[i].key) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            status = Status::BadArg;
            return false;
        }
    }
    status = Status::Ok;
    return true;
}

}
