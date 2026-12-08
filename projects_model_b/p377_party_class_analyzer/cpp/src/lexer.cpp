#include "common.hpp"

namespace engine {

using namespace std;

vector<string> lex_tokenize(const string &raw) {
    // Manual whitespace scan keeps behaviour identical across the four ports.
    vector<string> tokens;
    string current;
    for (char ch : raw) {
        if (isspace(static_cast<unsigned char>(ch)) != 0) {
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

bool lex_valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (isalnum(code) == 0 && ch != '_') {
            return false;
        }
        if (code > 127) {
            return false;
        }
    }
    return true;
}

Status lex_decode_int(const string &text, int low, int high, int &value) {
    // Strict digits, no leading zeros, no '+' sign, no trailing garbage.
    if (text.empty()) {
        return Status::BadArg;
    }
    bool negative = text[0] == '-';
    string body = negative ? text.substr(1) : text;
    if (body.empty() || body.size() > 4) {
        return Status::BadArg;
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
    }
    if (body.size() > 1 && body[0] == '0') {
        return Status::BadArg;
    }
    int parsed = 0;
    for (char ch : body) {
        parsed = parsed * 10 + (ch - '0');
    }
    if (negative) {
        if (body != "0" && low >= 0) {
            return Status::BadArg;
        }
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return Status::BadArg;
    }
    value = parsed;
    return Status::Ok;
}

Status lex_parse_pairs(const vector<string> &tokens,
                       const unordered_set<string> &allowed,
                       map<string, string> &pairs) {
    pairs.clear();
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos) {
            return Status::Syntax;
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (key.empty() || value.empty()) {
            return Status::Syntax;
        }
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (allowed.find(key) == allowed.end()) {
            return Status::BadArg;
        }
        if (pairs.find(key) != pairs.end()) {
            return Status::BadArg;
        }
        pairs[key] = value;
    }
    return Status::Ok;
}

}  // namespace engine
