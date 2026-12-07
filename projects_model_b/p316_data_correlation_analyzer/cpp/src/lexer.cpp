#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' ||
           ch == '\f';
}

bool isAlphaChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool isDigitChar(char ch) { return ch >= '0' && ch <= '9'; }

bool isWordChar(char ch) { return isAlphaChar(ch) || isDigitChar(ch) || ch == '_'; }

}  // namespace

vector<string> splitLine(const string &raw) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < raw.size(); ++index) {
        char ch = raw[index];
        if (isSpace(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

void splitCommand(const vector<string> &tokens, string &verb,
                  vector<string> &args) {
    args.clear();
    verb.clear();
    if (tokens.empty()) {
        return;
    }
    for (size_t index = 0; index < tokens[0].size(); ++index) {
        verb.push_back(static_cast<char>(toupper(tokens[0][index])));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        args.push_back(tokens[index]);
    }
}

void decodeKv(const vector<string> &tokens, map<string, string> &pairs) {
    pairs.clear();
    for (size_t index = 0; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        int marks = 0;
        size_t at = 0;
        for (size_t pos = 0; pos < token.size(); ++pos) {
            if (token[pos] == '=') {
                marks += 1;
                at = pos;
            }
        }
        if (marks != 1) {
            throw CliError("SYNTAX");
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (key.empty() || value.empty()) {
            throw CliError("SYNTAX");
        }
        if (pairs.find(key) != pairs.end()) {
            throw CliError("DUP_KEY");
        }
        pairs[key] = value;
    }
}

string parseId(const string &raw) {
    if (raw.empty() || raw.size() > 16) {
        throw CliError("ARG");
    }
    for (size_t index = 0; index < raw.size(); ++index) {
        if (!isWordChar(raw[index])) {
            throw CliError("ARG");
        }
    }
    return raw;
}

string parseVar(const string &raw) {
    if (raw.empty() || raw.size() > 8) {
        throw CliError("ARG");
    }
    if (!isAlphaChar(raw[0])) {
        throw CliError("ARG");
    }
    for (size_t index = 1; index < raw.size(); ++index) {
        if (!isWordChar(raw[index])) {
            throw CliError("ARG");
        }
    }
    return raw;
}

i64 parseBounded(const string &raw, i64 low, i64 high,
                 const string &rangeCode) {
    if (raw.empty()) {
        throw CliError("ARG");
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= raw.size()) {
        throw CliError("ARG");
    }
    size_t start = index;
    for (; index < raw.size(); ++index) {
        if (!isDigitChar(raw[index])) {
            throw CliError("ARG");
        }
    }
    size_t digits = raw.size() - start;
    if (digits > 9) {
        throw CliError(rangeCode);
    }
    if (digits > 1 && raw[start] == '0') {
        throw CliError("ARG");
    }
    i64 value = 0;
    for (index = start; index < raw.size(); ++index) {
        value = value * 10 + static_cast<i64>(raw[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw CliError(rangeCode);
    }
    return value;
}

}  // namespace engine
