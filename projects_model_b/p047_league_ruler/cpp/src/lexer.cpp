#include "common.hpp"

namespace engine {

std::string status_code(Status status) {
    switch (status) {
    case Status::Ok: return "OK";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Syntax: return "SYNTAX";
    case Status::Bounds: return "BOUNDS";
    case Status::Duplicate: return "DUPLICATE";
    case Status::Policy: return "POLICY";
    case Status::Rollback: return "ROLLBACK";
    }
    return "SYNTAX";
}

void fail(Status status) {
    throw ProtocolError(status);
}

Params parse_command(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty() || tokens.size() > 10) {
        fail(Status::Syntax);
    }
    const std::string &command = tokens[0];
    for (char character : command) {
        if (!std::isupper(static_cast<unsigned char>(character))) {
            fail(Status::Syntax);
        }
    }
    Params params;
    params.command = command;
    for (std::size_t index = 1; index < tokens.size(); ++index) {
        const std::string &arg = tokens[index];
        const std::size_t equal = arg.find('=');
        if (equal == std::string::npos || equal == 0 || equal + 1 == arg.size() ||
            arg.find('=', equal + 1) != std::string::npos) {
            fail(Status::Syntax);
        }
        const std::string key = arg.substr(0, equal);
        const std::string value = arg.substr(equal + 1);
        for (char character : key) {
            if (character == '_') {
                continue;
            }
            if (!std::islower(static_cast<unsigned char>(character))) {
                fail(Status::Syntax);
            }
        }
        if (params.has(key)) {
            fail(Status::Syntax);
        }
        params.values.emplace(key, value);
    }
    return params;
}

void ensure_keys(const Params &params, const std::vector<std::string> &required,
                 const std::vector<std::string> &optional) {
    std::set<std::string> allowed(required.begin(), required.end());
    allowed.insert(optional.begin(), optional.end());
    for (const std::string &key : required) {
        if (!params.has(key)) {
            fail(Status::BadArg);
        }
    }
    for (const auto &entry : params.values) {
        if (allowed.count(entry.first) == 0) {
            fail(Status::Syntax);
        }
    }
}

i64 require_int(const Params &params, const std::string &key, i64 low, i64 high) {
    const auto found = params.values.find(key);
    if (found == params.values.end()) {
        fail(Status::BadArg);
    }
    const std::string &raw = found->second;
    std::size_t start = 0;
    if (!raw.empty() && raw[0] == '-') {
        start = 1;
    }
    if (start >= raw.size() || raw.size() - start > 12) {
        fail(start >= raw.size() ? Status::BadArg : Status::Bounds);
    }
    for (std::size_t index = start; index < raw.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(raw[index]))) {
            fail(Status::BadArg);
        }
    }
    i64 value = 0;
    try {
        value = std::stoll(raw);
    } catch (const std::exception &) {
        fail(Status::Bounds);
    }
    if (value < low || value > high) {
        fail(Status::Bounds);
    }
    return value;
}

std::string require_ident(const Params &params, const std::string &key, std::size_t max_len) {
    const auto found = params.values.find(key);
    if (found == params.values.end()) {
        fail(Status::BadArg);
    }
    const std::string &value = found->second;
    if (value.empty() || value.size() > max_len) {
        fail(value.empty() ? Status::BadArg : Status::Bounds);
    }
    for (char character : value) {
        const unsigned char code = static_cast<unsigned char>(character);
        if (!std::isalnum(code) && character != '_' && character != '-') {
            fail(Status::BadArg);
        }
    }
    return value;
}

}  // namespace engine
