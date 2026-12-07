#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

ParseResult engine::parse_integer(const string &token) {
    ParseResult result;
    if (token.empty()) {
        result.error = "ERR TYPE";
        return result;
    }
    size_t pos = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos == token.size()) {
        result.error = "ERR TYPE";
        return result;
    }
    i64 magnitude = 0;
    for (; pos < token.size(); pos += 1) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            result.error = "ERR TYPE";
            return result;
        }
        if (magnitude > (MAX_ABS - (ch - '0')) / 10) {
            result.error = "ERR RANGE";
            return result;
        }
        magnitude = magnitude * 10 + (ch - '0');
    }
    result.ok = true;
    result.value = negative ? -magnitude : magnitude;
    return result;
}

bool engine::valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::exact_arity(const vector<string> &tokens, size_t expected) {
    return tokens.size() == expected;
}

bool engine::arity_between(const vector<string> &tokens, size_t low, size_t high) {
    return tokens.size() >= low && tokens.size() <= high;
}

bool engine::decode_required(const vector<string> &tokens, size_t first,
                             vector<i64> &values, string &error) {
    values.clear();
    for (size_t index = first; index < tokens.size(); index += 1) {
        ParseResult decoded = parse_integer(tokens[index]);
        if (!decoded.ok) {
            error = decoded.error;
            return false;
        }
        values.push_back(decoded.value);
    }
    return true;
}
