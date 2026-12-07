#include "common.hpp"

namespace engine {
namespace {

bool space_char(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

}  // namespace

ParsedLine lex_decode(const std::string &raw) {
    std::size_t begin = 0;
    std::size_t end = raw.size();
    while (begin < end && space_char(raw[begin])) {
        ++begin;
    }
    while (end > begin && space_char(raw[end - 1])) {
        --end;
    }
    if (begin == end) {
        return ParsedLine{true, Status::Ok, "", Args{}};
    }
    std::istringstream stream(raw.substr(begin, end - begin));
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens[0].find('=') != std::string::npos) {
        return ParsedLine{false, Status::Syntax, "", Args{}};
    }
    Args args;
    for (std::size_t index = 1; index < tokens.size(); ++index) {
        const std::string &part = tokens[index];
        const std::size_t equals = part.find('=');
        if (equals == std::string::npos || equals == 0 || equals + 1 == part.size()) {
            return ParsedLine{false, Status::Syntax, "", Args{}};
        }
        const std::string key = part.substr(0, equals);
        if (args.count(key) != 0) {
            return ParsedLine{false, Status::Syntax, "", Args{}};
        }
        args[key] = part.substr(equals + 1);
    }
    return ParsedLine{false, Status::Ok, tokens[0], args};
}

bool lex_parse_int(const std::string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        sign = text[pos] == '-' ? -1 : 1;
        ++pos;
    }
    if (pos == text.size()) {
        return false;
    }
    i64 value = 0;
    for (; pos < text.size(); ++pos) {
        const char ch = text[pos];
        if (std::isdigit(static_cast<unsigned char>(ch)) == 0) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high + 1) {
            return false;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

}  // namespace engine
