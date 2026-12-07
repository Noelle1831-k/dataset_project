#include "common.hpp"

#include <exception>

using namespace std;
using namespace engine;

vector<string> Lexer::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool Lexer::parseInteger(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t first = (text[0] == '+' || text[0] == '-') ? 1U : 0U;
    if (first == text.size()) {
        return false;
    }
    for (size_t index = first; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return false;
        }
    }
    try {
        value = stoll(text);
    } catch (const exception &) {
        return false;
    }
    return value >= INT_MIN && value <= INT_MAX;
}

bool Lexer::validId(const string &text) {
    if (text.empty() || text.size() > static_cast<size_t>(ID_LENGTH)) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string Lexer::canonicalId(const string &text) {
    return validId(text) ? upper(text) : string();
}

bool Lexer::validTitle(const string &text) {
    if (text.empty() || text.size() > static_cast<size_t>(TITLE_LENGTH)) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' &&
            ch != '.' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool Lexer::splitPair(const string &text, string &key, string &value) {
    size_t at = text.find('=');
    if (at == string::npos || at == 0 || at + 1 >= text.size()) {
        return false;
    }
    key = lower(text.substr(0, at));
    value = text.substr(at + 1);
    return true;
}

string Lexer::upper(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

string Lexer::lower(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}
