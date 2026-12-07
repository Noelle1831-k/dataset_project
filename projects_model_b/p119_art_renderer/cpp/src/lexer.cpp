#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> lex::split(const string &line) {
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

string lex::upper(string value) {
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return value;
}

bool lex::parseInt(const string &token, i64 low, i64 high, i64 &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    if (start >= token.size()) {
        return false;
    }
    size_t digits = token.size() - start;
    if (digits > 18) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    i64 value = 0;
    for (size_t index = start; index < token.size(); ++index) {
        value = value * 10 + static_cast<i64>(token[index] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool lex::resolveId(const string &token, string &out) {
    if (token.empty() || static_cast<i64>(token.size()) > kIdMax) {
        return false;
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    out = token;
    for (char &ch : out) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return true;
}

bool lex::resolveKind(const string &token, string &out) {
    string upperToken = upper(token);
    if (upperToken == "BLUR" || upperToken == "SHARPEN" || upperToken == "POSTERIZE" ||
        upperToken == "GRAIN" || upperToken == "EDGE") {
        out = upperToken;
        return true;
    }
    return false;
}
