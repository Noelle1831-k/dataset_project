#include "app.hpp"

namespace vst {
namespace {

bool ascii_space(unsigned char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\v' || ch == '\f';
}

bool ascii_alnum(unsigned char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

}  // namespace

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() &&
               ascii_space(static_cast<unsigned char>(line[pos]))) {
            ++pos;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t begin = pos;
        while (pos < line.size() &&
               !ascii_space(static_cast<unsigned char>(line[pos]))) {
            ++pos;
        }
        tokens.push_back(line.substr(begin, pos - begin));
    }
    return tokens;
}

bool valid_id(const std::string& value) {
    if (value.empty() || value.size() > static_cast<std::size_t>(MAX_ID)) {
        return false;
    }
    for (char ch : value) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (!ascii_alnum(uch) && uch != '_' && uch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_lang(const std::string& value) {
    if (value.size() < 2 || value.size() > static_cast<std::size_t>(MAX_LANG)) {
        return false;
    }
    for (char ch : value) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

bool valid_text(const std::string& value) {
    if (value.empty() || value.size() > static_cast<std::size_t>(MAX_TEXT)) {
        return false;
    }
    for (char ch : value) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (uch < 32 || uch > 126) {
            return false;
        }
    }
    return true;
}

bool parse_text(const std::vector<std::string>& tokens, std::size_t start,
                std::string& out) {
    if (tokens.size() <= start) {
        return false;
    }
    out.clear();
    for (std::size_t i = start; i < tokens.size(); ++i) {
        if (i != start) {
            out.push_back(' ');
        }
        out.append(tokens[i]);
    }
    return valid_text(out);
}

UIntResult parse_uint(const std::string& token, long long low, long long high) {
    UIntResult result;
    if (token.empty()) {
        result.error = "ARG";
        return result;
    }
    unsigned long long value = 0;
    bool overflow = false;
    const unsigned long long limit = static_cast<unsigned long long>(high);
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            result.error = "ARG";
            return result;
        }
        if (overflow) {
            continue;
        }
        unsigned long long digit = static_cast<unsigned long long>(ch - '0');
        if (value > limit / 10) {
            overflow = true;
        } else {
            value = value * 10 + digit;
            if (value > limit) {
                overflow = true;
            }
        }
    }
    if (overflow || value < static_cast<unsigned long long>(low) ||
        value > limit) {
        result.error = "RANGE";
        return result;
    }
    result.value = static_cast<long long>(value);
    return result;
}

std::string fail(const char* code) {
    return std::string("ERR ") + code;
}

}  // namespace vst
