#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

constexpr size_t MAX_DIGITS = 9;

bool asciiDigits(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

}  // namespace

vector<string> engine::splitTokens(const string &line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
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

i64 engine::decodeInt(const string &text, i64 low, i64 high) {
    bool negative = !text.empty() && text.front() == '-';
    string body = negative ? text.substr(1) : text;
    if (!asciiDigits(body) || body.size() > MAX_DIGITS) {
        throw LexError(Status::BadArg);
    }
    i64 value = stoll(text);
    if (value < low || value > high) {
        throw LexError(Status::Range);
    }
    return value;
}

string engine::decodeIdent(const string &text) {
    if (text.empty() || text.size() > IDENT_MAX) {
        throw LexError(Status::BadArg);
    }
    for (char ch : text) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_' && ch != '-') {
            throw LexError(Status::BadArg);
        }
    }
    return text;
}

string engine::decodeCategory(const string &text) {
    if (text.size() < CATEGORY_MIN || text.size() > CATEGORY_MAX) {
        throw LexError(Status::BadArg);
    }
    for (char ch : text) {
        if (ch < 'A' || ch > 'Z') {
            throw LexError(Status::BadArg);
        }
    }
    return text;
}

unordered_map<string, string> engine::parseOptions(
    const vector<string> &tokens, const set<string> &allowed) {
    unordered_map<string, string> options;
    for (const string &token : tokens) {
        if (count(token.begin(), token.end(), '=') != 1) {
            throw LexError(Status::Syntax);
        }
        size_t split = token.find('=');
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (value.empty() || allowed.find(key) == allowed.end()) {
            throw LexError(Status::BadArg);
        }
        if (options.find(key) != options.end()) {
            throw LexError(Status::BadArg);
        }
        options[key] = value;
    }
    return options;
}

void engine::requireArity(const vector<string> &tokens, size_t expected) {
    if (tokens.size() != expected) {
        throw LexError(Status::Syntax);
    }
}
