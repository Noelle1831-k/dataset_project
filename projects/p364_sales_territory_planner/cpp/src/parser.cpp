#include "app.hpp"

#include <cctype>

using namespace std;

namespace {
const string ALPHA = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string DIGITS = "0123456789";
const string PUNCT = "_-.";
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool isIdentifier(const string &value) {
    if (value.empty() || value.size() > static_cast<size_t>(MAX_TOKEN)) {
        return false;
    }
    for (size_t i = 0; i < value.size(); i += 1) {
        char ch = value[i];
        if (ALPHA.find(ch) == string::npos && DIGITS.find(ch) == string::npos &&
            PUNCT.find(ch) == string::npos) {
            return false;
        }
    }
    return true;
}

string requireIdentifier(const string &value) {
    if (!isIdentifier(value)) {
        throw InputError("ARG");
    }
    return value;
}

long long parseInteger(const string &value, long long low, long long high) {
    if (value.empty()) {
        throw InputError("ARG");
    }
    size_t index = value[0] == '-' ? 1 : 0;
    if (index == value.size()) {
        throw InputError("ARG");
    }
    long long number = 0;
    while (index < value.size()) {
        char ch = value[index];
        if (ch < '0' || ch > '9') {
            throw InputError("ARG");
        }
        if (number > 100000000000000LL) {
            throw InputError("ARG");
        }
        number = number * 10 + static_cast<long long>(ch - '0');
        index += 1;
    }
    if (value[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        throw InputError("ARG");
    }
    return number;
}

void requireArity(const vector<string> &tokens, size_t count) {
    if (tokens.size() != count) {
        throw InputError("SYNTAX");
    }
}

bool decodeCommand(const string &line, Decoded &out) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        out.blank = true;
        out.command.clear();
        out.args.clear();
        return false;
    }
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(toupper(static_cast<unsigned char>(command[i])));
    }
    if (!isIdentifier(command)) {
        throw InputError("SYNTAX");
    }
    out.blank = false;
    out.command = command;
    out.args.assign(tokens.begin() + 1, tokens.end());
    return true;
}
