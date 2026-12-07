#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
vector<string> splitLine(const string &line) {
    vector<string> parts;
    string token;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!token.empty()) {
                parts.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) parts.push_back(token);
    return parts;
}

bool isIdentifier(const string &text) {
    if (text.empty() || text.size() > 24) return false;
    unsigned char first = static_cast<unsigned char>(text[0]);
    if (!isalpha(first)) return false;
    for (char ch : text) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!isalnum(value) && ch != '_') return false;
    }
    return true;
}

i64 parseIntStrict(const string &text) {
    if (text.empty()) throw EngineError("ARG");
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) throw EngineError("ARG");
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) throw EngineError("ARG");
    }
    if (text.size() - start > 15) throw EngineError("ARG");
    i64 value = strtoll(text.c_str(), nullptr, 10);
    if (value > MAX_VALUE || value < -MAX_VALUE) throw EngineError("ARG");
    return value;
}

vector<Token> tokenize(const string &expr) {
    vector<Token> tokens;
    size_t index = 0;
    while (index < expr.size()) {
        unsigned char ch = static_cast<unsigned char>(expr[index]);
        if (isspace(ch)) {
            ++index;
        } else if (isdigit(ch)) {
            size_t end = index + 1;
            while (end < expr.size() &&
                   isdigit(static_cast<unsigned char>(expr[end]))) ++end;
            tokens.push_back({TokenKind::Num, expr.substr(index, end - index)});
            index = end;
        } else if (isalpha(ch) || ch == '_') {
            size_t end = index + 1;
            while (end < expr.size()) {
                unsigned char next = static_cast<unsigned char>(expr[end]);
                if (!isalnum(next) && next != '_') break;
                ++end;
            }
            tokens.push_back({TokenKind::Ident, expr.substr(index, end - index)});
            index = end;
        } else {
            TokenKind kind = TokenKind::Eof;
            if (ch == '(') kind = TokenKind::Lp;
            else if (ch == ')') kind = TokenKind::Rp;
            else if (ch == ',') kind = TokenKind::Comma;
            else if (string("+-*/%^").find(ch) != string::npos) kind = TokenKind::Op;
            else throw EngineError("SYNTAX");
            tokens.push_back({kind, string(1, static_cast<char>(ch))});
            ++index;
        }
    }
    tokens.push_back({TokenKind::Eof, ""});
    return tokens;
}

string normalized(const vector<Token> &tokens) {
    string text;
    for (const Token &token : tokens) {
        if (token.kind != TokenKind::Eof) text += token.text;
    }
    return text;
}
}  // namespace engine
