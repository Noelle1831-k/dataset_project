#include "common.hpp"

namespace engine {

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Status parse_uint(const std::string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return Status::BadArg;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return Status::BadRange;
        }
    }
    if (value < low) {
        return Status::BadRange;
    }
    out = value;
    return Status::Ok;
}

bool parse_pair(const std::string &token, std::string &key, std::string &value) {
    const std::size_t split = token.find('=');
    if (split == std::string::npos || split == 0 || split + 1 >= token.size()) {
        return false;
    }
    key = token.substr(0, split);
    value = token.substr(split + 1);
    return value.find('=') == std::string::npos;
}

const char *status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "SYNTAX";
        case Status::BadRange: return "RANGE";
        case Status::BadField: return "BAD_FIELD";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Conflict: return "CONFLICT";
        case Status::Unknown: return "UNKNOWN";
        case Status::Ok: return "OK";
    }
    return "UNKNOWN";
}

}  // namespace engine
