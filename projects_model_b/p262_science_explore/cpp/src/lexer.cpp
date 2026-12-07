#include "common.hpp"

#include <cctype>

namespace engine {

std::vector<std::string> Lexer::splitLine(const std::string& raw) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : raw) {
        if (std::isspace(static_cast<unsigned char>(ch)) != 0) {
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

i64 Lexer::decodeInt(const std::string& token, i64 low, i64 high,
                     const std::string& code) {
    if (token.empty()) {
        throw CommandError{"SYNTAX"};
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        throw CommandError{"SYNTAX"};
    }
    for (std::size_t index = start; index < token.size(); ++index) {
        if (std::isdigit(static_cast<unsigned char>(token[index])) == 0) {
            throw CommandError{"SYNTAX"};
        }
    }
    const std::string body = token.substr(start);
    if (body.size() > 12) {
        throw CommandError{"RANGE"};
    }
    const i64 value = std::stoll(token);
    if (value < low || value > high) {
        throw CommandError{code};
    }
    return value;
}

std::string Lexer::decodeId(const std::string& token) {
    if (token.empty() || token.size() > 16) {
        throw CommandError{"BAD_ID"};
    }
    const unsigned char head = static_cast<unsigned char>(token[0]);
    if (head >= 128 || std::isalpha(head) == 0) {
        throw CommandError{"BAD_ID"};
    }
    for (char ch : token) {
        const unsigned char code = static_cast<unsigned char>(ch);
        if (code >= 128) {
            throw CommandError{"BAD_ID"};
        }
        if (std::isalnum(code) == 0 && ch != '_') {
            throw CommandError{"BAD_ID"};
        }
    }
    return token;
}

std::string Lexer::decodeKeyword(const std::string& token,
                                 const std::vector<std::string>& allowed,
                                 const std::string& code) {
    for (const std::string& candidate : allowed) {
        if (candidate == token) {
            return token;
        }
    }
    throw CommandError{code};
}

void Lexer::expectArity(const std::vector<std::string>& tokens,
                        std::size_t count) {
    if (tokens.size() != count) {
        throw CommandError{"ARG_COUNT"};
    }
}

}  // namespace engine
