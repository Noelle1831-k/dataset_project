#include "common.hpp"

namespace engine {

[[noreturn]] void fail(Status status) {
    throw EngineError{status};
}

std::string status_code(Status status) {
    switch (status) {
    case Status::BadArg: return "BAD_ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Limit: return "LIMIT";
    case Status::Syntax: return "SYNTAX";
    default: return "OK";
    }
}

bool Command::has(const std::string &key) const {
    return args.find(key) != args.end();
}

Command parse_line(const std::string &line) {
    std::istringstream stream(line);
    Command command;
    if (!(stream >> command.verb)) fail(Status::Syntax);
    std::transform(command.verb.begin(), command.verb.end(),
                   command.verb.begin(), [](unsigned char c) {
                       return static_cast<char>(std::toupper(c));
                   });
    std::string token;
    while (stream >> token) {
        std::size_t split = token.find('=');
        if (split == std::string::npos || split == 0 || split + 1 == token.size()) {
            fail(Status::Syntax);
        }
        std::string key = token.substr(0, split);
        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        if (command.args.find(key) != command.args.end()) fail(Status::Syntax);
        command.args[key] = token.substr(split + 1);
    }
    return command;
}

i64 parse_int(const std::string &raw, i64 low, i64 high) {
    if (raw.empty()) fail(Status::BadArg);
    std::size_t cursor = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        cursor = 1;
    }
    if (cursor == raw.size()) fail(Status::BadArg);
    i64 value = 0;
    for (; cursor < raw.size(); ++cursor) {
        char digit = raw[cursor];
        if (digit < '0' || digit > '9') fail(Status::BadArg);
        i64 numeric = digit - '0';
        if (value > (INT64_MAX - numeric) / 10) fail(Status::BadArg);
        value = value * 10 + numeric;
    }
    if (negative) value = -value;
    if (value < low || value > high) fail(Status::BadArg);
    return value;
}

i64 arg_int(const Command &cmd, const std::string &key, i64 low, i64 high,
            std::optional<i64> fallback) {
    auto found = cmd.args.find(key);
    if (found == cmd.args.end()) {
        if (!fallback.has_value()) fail(Status::BadArg);
        return *fallback;
    }
    return parse_int(found->second, low, high);
}

std::string arg_text(const Command &cmd, const std::string &key) {
    auto found = cmd.args.find(key);
    if (found == cmd.args.end()) fail(Status::BadArg);
    return found->second;
}

std::string parse_hex(const std::string &raw) {
    std::size_t start = (!raw.empty() && raw[0] == '#') ? 1 : 0;
    if (raw.size() - start != 6) fail(Status::BadArg);
    std::string code;
    for (std::size_t i = start; i < raw.size(); ++i) {
        if (!std::isxdigit(static_cast<unsigned char>(raw[i]))) fail(Status::BadArg);
        code.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(raw[i]))));
    }
    return code;
}

bool valid_id(const std::string &value) {
    if (value.empty() || value.size() > 16) return false;
    for (char c : value) {
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_name(const std::string &value) {
    if (value.empty() || value.size() > 32) return false;
    for (char c : value) {
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-')) {
            return false;
        }
    }
    return true;
}

Rgb hex_rgb(const std::string &code) {
    auto digit = [](char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return c - 'a' + 10;
    };
    return Rgb{digit(code[0]) * 16 + digit(code[1]),
               digit(code[2]) * 16 + digit(code[3]),
               digit(code[4]) * 16 + digit(code[5])};
}

} // namespace engine
