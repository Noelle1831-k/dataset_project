#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenizeLine(const string &line) {
    vector<string> tokens;
    string token;
    for (char shape : line) {
        unsigned char code = static_cast<unsigned char>(shape);
        if (isspace(code)) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(shape);
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

void engine::requireArgc(const vector<string> &tokens, size_t expected,
                         const string &usage) {
    if (tokens.size() != expected) {
        throw EngineError(Status::BadArg, "SYNTAX", usage);
    }
}

i64 engine::decodeInt(const string &token, const string &label, bool hasLow,
                      i64 low, bool hasHigh, i64 high) {
    if (token.empty()) {
        throw EngineError(Status::BadArg, "SYNTAX", label);
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start == token.size()) {
        throw EngineError(Status::BadArg, "SYNTAX", label);
    }
    i64 value = 0;
    bool overflow = false;
    for (size_t index = start; index < token.size(); index += 1) {
        char digit = token[index];
        if (digit < '0' || digit > '9') {
            throw EngineError(Status::BadArg, "SYNTAX", label);
        }
        if (value > 100000000000000000LL) {
            overflow = true;
        } else {
            value = value * 10 + (digit - '0');
        }
    }
    if (overflow) {
        value = 1000000000000000000LL;
    }
    if (negative) {
        value = -value;
    }
    if (hasLow && value < low) {
        throw EngineError(Status::BadArg, "DOMAIN", label);
    }
    if (hasHigh && value > high) {
        throw EngineError(Status::BadArg, "DOMAIN", label);
    }
    return value;
}

string engine::decodeUid(const string &token) {
    if (token.empty() || token.size() > 12) {
        throw EngineError(Status::BadArg, "SYNTAX", "uid");
    }
    for (char shape : token) {
        bool digit = shape >= '0' && shape <= '9';
        bool upper = shape >= 'A' && shape <= 'Z';
        bool lower = shape >= 'a' && shape <= 'z';
        if (!digit && !upper && !lower && shape != '_' && shape != '-') {
            throw EngineError(Status::BadArg, "SYNTAX", "uid");
        }
    }
    return token;
}

string engine::decodeChoice(const string &token, const vector<string> &allowed,
                            const string &label) {
    string normalized = upperText(token);
    if (find(allowed.begin(), allowed.end(), normalized) == allowed.end()) {
        throw EngineError(Status::BadArg, "DOMAIN", label);
    }
    return normalized;
}

string engine::upperText(const string &text) {
    string result = text;
    for (char &shape : result) {
        shape = static_cast<char>(toupper(static_cast<unsigned char>(shape)));
    }
    return result;
}

bool engine::lessText(const string &left, const string &right) {
    return left < right;
}
