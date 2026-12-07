#include "common.hpp"

namespace engine {
using namespace std;

vector<string> splitTokens(const string &line) {
    vector<string> tokens;
    string current;
    for (char raw : line) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (std::isspace(ch) != 0) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(raw);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

i64 decodeInt(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw EngineError("ARG");
    }
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos >= text.size()) {
        throw EngineError("ARG");
    }
    i64 magnitude = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            throw EngineError("ARG");
        }
        i64 digit = static_cast<i64>(ch - '0');
        if (magnitude > (std::numeric_limits<i64>::max() - digit) / 10) {
            throw EngineError("RANGE");
        }
        magnitude = magnitude * 10 + digit;
    }
    i64 value = negative ? -magnitude : magnitude;
    if (value < low || value > high) {
        throw EngineError("RANGE");
    }
    return value;
}

string decodeName(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        throw EngineError("ARG");
    }
    for (char ch : text) {
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool extra = ch == '_' || ch == '-';
        if (!digit && !lower && !upper && !extra) {
            throw EngineError("ARG");
        }
    }
    return text;
}

string decodeWord(const string &text) {
    if (text.empty()) {
        throw EngineError("ARG");
    }
    string result;
    result.reserve(text.size());
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!letter) {
            throw EngineError("ARG");
        }
        result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
    }
    return result;
}

void requireArity(const vector<string> &args, size_t expected) {
    if (args.size() != expected) {
        throw EngineError("SYNTAX");
    }
}

ParsedLine parseLine(const string &line) {
    ParsedLine parsed;
    vector<string> tokens = splitTokens(line);
    if (tokens.empty()) {
        return parsed;
    }
    if (tokens.size() > MAX_TOKENS) {
        throw EngineError("SYNTAX");
    }
    parsed.command = tokens[0];
    for (char &ch : parsed.command) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        parsed.args.push_back(tokens[i]);
    }
    return parsed;
}

}  // namespace engine
