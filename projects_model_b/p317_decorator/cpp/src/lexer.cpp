#include "common.hpp"

#include <cctype>

namespace engine {

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

}  // namespace

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space(line[index])) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        const std::size_t start = index;
        while (index < line.size() && !is_space(line[index])) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

void expect_arity(const std::vector<std::string>& tokens, std::size_t low,
                  std::size_t high) {
    if (tokens.size() < low || tokens.size() > high) {
        throw ProtocolError("BAD_SYNTAX");
    }
}

std::string decode_word(const std::string& token, std::size_t limit) {
    if (token.empty() || token.size() > limit) {
        throw ProtocolError("BAD_SYNTAX");
    }
    const char first = token[0];
    if (!std::isalpha(static_cast<unsigned char>(first))) {
        throw ProtocolError("BAD_SYNTAX");
    }
    for (const char ch : token) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            throw ProtocolError("BAD_SYNTAX");
        }
    }
    return token;
}

std::string decode_command(const std::string& token) {
    std::string word = decode_word(token, MAX_CMD_LEN);
    for (char& ch : word) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return word;
}

i64 decode_int(const std::string& token) {
    if (token.empty()) {
        throw ProtocolError("BAD_SYNTAX");
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= token.size()) {
        throw ProtocolError("BAD_SYNTAX");
    }
    i64 value = 0;
    for (; index < token.size(); ++index) {
        const char ch = token[index];
        if (ch < '0' || ch > '9') {
            throw ProtocolError("BAD_SYNTAX");
        }
        value = value * 10 + (ch - '0');
        if (value > MAX_ABS_INT) {
            throw ProtocolError("BAD_SYNTAX");
        }
    }
    return negative ? -value : value;
}

i64 decode_int_in(const std::string& token, i64 low, i64 high) {
    const i64 value = decode_int(token);
    if (value < low || value > high) {
        throw ProtocolError("BAD_ARG");
    }
    return value;
}

}  // namespace engine
