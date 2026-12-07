#include "common.hpp"

namespace engine {

const char *status_code(Status status) {
    switch (status) {
    case Status::Ok: return "OK";
    case Status::Syntax: return "SYNTAX";
    case Status::UnknownCommand: return "UNKNOWN_CMD";
    case Status::Arg: return "ARG";
    case Status::Type: return "TYPE";
    case Status::Domain: return "DOMAIN";
    case Status::Conflict: return "CONFLICT";
    case Status::NotFound: return "NOT_FOUND";
    case Status::RollbackDepth: return "ROLLBACK_DEPTH";
    }
    return "ARG";
}

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Args parse_args(const std::vector<std::string> &tokens) {
    Args args;
    for (const auto &token : tokens) {
        std::size_t split = token.find('=');
        if (split == std::string::npos) {
            throw ProtocolError(Status::Syntax);
        }
        std::string key = token.substr(0, split);
        std::string value = token.substr(split + 1);
        if (key.empty() || value.empty() || args.find(key) != args.end()) {
            throw ProtocolError(Status::Arg);
        }
        args[key] = value;
    }
    return args;
}

bool valid_name(const std::string &value, std::size_t limit) {
    if (value.empty() || value.size() > limit) {
        return false;
    }
    for (std::size_t index = 0; index < value.size(); ++index) {
        char ch = value[index];
        if (index == 0 && !std::isalnum(static_cast<unsigned char>(ch))) {
            return false;
        }
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

std::optional<i64> decode_int(const Args &args, const std::string &key, bool required) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            throw ProtocolError(Status::Arg);
        }
        return std::nullopt;
    }
    const std::string &text = found->second;
    std::size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        throw ProtocolError(Status::Type);
    }
    for (std::size_t index = start; index < text.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(text[index]))) {
            throw ProtocolError(Status::Type);
        }
    }
    try {
        return static_cast<i64>(std::stoll(text));
    } catch (const std::exception &) {
        throw ProtocolError(Status::Domain);
    }
}

void require_keys(const Args &args, std::initializer_list<const char *> allowed,
                  std::initializer_list<const char *> required) {
    for (const auto &entry : args) {
        bool known = false;
        for (const char *name : allowed) {
            if (entry.first == name) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw ProtocolError(Status::Arg);
        }
    }
    for (const char *name : required) {
        if (args.find(name) == args.end()) {
            throw ProtocolError(Status::Arg);
        }
    }
}

} // namespace engine
