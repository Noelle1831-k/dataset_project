#include "common.hpp"

using namespace std;

namespace engine {

Status lex_tokenize(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    size_t index = 0;
    const size_t size = line.size();
    while (index < size && isspace(static_cast<unsigned char>(line[index])) != 0) {
        ++index;
    }
    if (index >= size) {
        return Status::Empty;
    }
    while (index < size) {
        const size_t start = index;
        while (index < size && isspace(static_cast<unsigned char>(line[index])) == 0) {
            ++index;
        }
        const std::string token = line.substr(start, index - start);
        if (token.size() > MAX_TOKEN_LEN) {
            out.clear();
            return Status::BadArg;
        }
        out.push_back(token);
        while (index < size && isspace(static_cast<unsigned char>(line[index])) != 0) {
            ++index;
        }
    }
    return Status::Ok;
}

bool lex_is_int(const std::string &token) {
    if (token.empty()) {
        return false;
    }
    const bool negative = token[0] == '-';
    const std::string body = negative ? token.substr(1) : token;
    if (body.empty() || body.size() > 19) {
        return false;
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    if (body.size() > 1 && body[0] == '0') {
        return false;
    }
    return true;
}

bool lex_parse_int(const std::string &token, i64 limit, i64 &value) {
    if (!lex_is_int(token)) {
        return false;
    }
    const bool negative = token[0] == '-';
    const std::string body = negative ? token.substr(1) : token;
    i64 accumulated = 0;
    for (char ch : body) {
        accumulated = accumulated * 10 + static_cast<i64>(ch - '0');
        if (accumulated > limit) {
            return false;
        }
    }
    value = negative ? -accumulated : accumulated;
    return true;
}

bool lex_parse_uint(const std::string &token, i64 limit, i64 &value) {
    if (!lex_is_int(token) || token[0] == '-') {
        return false;
    }
    i64 accumulated = 0;
    for (char ch : token) {
        accumulated = accumulated * 10 + static_cast<i64>(ch - '0');
        if (accumulated > limit) {
            return false;
        }
    }
    value = accumulated;
    return true;
}

bool lex_valid_name(const std::string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    const char head = token[0];
    const bool head_letter = (head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z');
    if (!head_letter && head != '_') {
        return false;
    }
    for (size_t index = 1; index < token.size(); ++index) {
        const char ch = token[index];
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_kind(const std::string &token) {
    for (const std::string &kind : KINDS) {
        if (token == kind) {
            return true;
        }
    }
    return false;
}

bool lex_split_pair(const std::string &token, std::string &left, std::string &right) {
    const size_t at = token.find(':');
    if (at == std::string::npos || at == 0 || at + 1 >= token.size()) {
        return false;
    }
    if (token.find(':', at + 1) != std::string::npos) {
        return false;
    }
    left = token.substr(0, at);
    right = token.substr(at + 1);
    return true;
}

}  // namespace engine
