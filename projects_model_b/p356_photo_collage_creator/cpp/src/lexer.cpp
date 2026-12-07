#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

vector<string> engine::lex_tokenize(const string &raw) {
    istringstream stream(raw);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string engine::lex_command(const string &token) {
    if (token.empty()) {
        throw EngineError("SYNTAX");
    }
    for (char character : token) {
        if (character < 'A' || character > 'Z') {
            throw EngineError("SYNTAX");
        }
    }
    return token;
}

string engine::lex_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        throw EngineError("TYPE");
    }
    for (char character : token) {
        bool letter = (character >= 'A' && character <= 'Z') ||
                      (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!letter && !digit && character != '_' && character != '-') {
            throw EngineError("TYPE");
        }
    }
    return token;
}

int engine::lex_uint(const string &token, int maximum) {
    if (token.empty()) {
        throw EngineError("TYPE");
    }
    i64 value = 0;
    for (char character : token) {
        if (character < '0' || character > '9') {
            throw EngineError("TYPE");
        }
        value = value * 10 + static_cast<i64>(character - '0');
        if (value > maximum) {
            throw EngineError("RANGE");
        }
    }
    return static_cast<int>(value);
}

string engine::lex_field(const string &token) {
    if (token.empty()) {
        throw EngineError("ARG");
    }
    char first = token.front();
    bool letter = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
    if (!letter && first != '_') {
        throw EngineError("ARG");
    }
    for (char character : token) {
        bool alpha = (character >= 'A' && character <= 'Z') ||
                     (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!alpha && !digit && character != '_') {
            throw EngineError("ARG");
        }
    }
    string lowered = token;
    for (char &character : lowered) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return lowered;
}

void engine::lex_arity(const vector<string> &tokens, size_t expected) {
    if (tokens.size() != expected) {
        throw EngineError("SYNTAX");
    }
}
