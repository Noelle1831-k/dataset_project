#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string& line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

bool engine::lex_identifier(const string& token) {
    if (token.empty() || token.size() > 32) return false;
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

Status engine::lex_integer(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) return Status::BadArg;
    size_t start = text[0] == '+' ? 1 : 0;
    if (start == text.size()) return Status::BadArg;
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) return Status::BadArg;
    }
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        value = value * 10 + (text[i] - '0');
        if (value > high) return Status::BadArg;
    }
    if (value < low) return Status::BadArg;
    out = value;
    return Status::Ok;
}
