#include "common.hpp"

namespace engine {

namespace {

bool is_digit_char(char c) {
    return c >= '0' && c <= '9';
}

bool is_lower_alpha(char c) {
    return c >= 'a' && c <= 'z';
}

std::vector<std::string> split_ws(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> parts;
    std::string part;
    while (stream >> part) {
        parts.push_back(part);
    }
    return parts;
}

}  // namespace

Token tokenize(const std::string &line) {
    Token token;
    std::vector<std::string> parts = split_ws(line);
    if (parts.empty()) {
        return token;
    }
    token.verb = parts[0];
    for (char &c : token.verb) {
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
        }
    }
    token.raw.assign(parts.begin() + 1, parts.end());
    return token;
}

bool valid_id(const std::string &value) {
    if (value.empty() || value.size() > 24) {
        return false;
    }
    for (char c : value) {
        bool ok = is_digit_char(c) || is_lower_alpha(c) ||
                  (c >= 'A' && c <= 'Z') || c == '_' || c == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool valid_target(const std::string &value) {
    if (value.empty() || value.size() > 32) {
        return false;
    }
    for (char c : value) {
        bool ok = is_digit_char(c) || is_lower_alpha(c) ||
                  (c >= 'A' && c <= 'Z') || c == '_' || c == '-' ||
                  c == '.' || c == '/';
        if (!ok) {
            return false;
        }
    }
    return true;
}

i64 decode_int(const std::string &value) {
    std::size_t start = 0;
    if (!value.empty() && (value[0] == '+' || value[0] == '-')) {
        start = 1;
    }
    if (value.size() - start < 1 || value.size() - start > 9) {
        throw CliError("BAD_INT");
    }
    i64 number = 0;
    for (std::size_t i = start; i < value.size(); ++i) {
        if (!is_digit_char(value[i])) {
            throw CliError("BAD_INT");
        }
        number = number * 10 + (value[i] - '0');
    }
    return start == 1 && value[0] == '-' ? -number : number;
}

i64 decode_bounded(const std::string &value, i64 low, i64 high) {
    i64 number = decode_int(value);
    if (number < low || number > high) {
        throw CliError("RANGE");
    }
    return number;
}

Args split_args(const std::vector<std::string> &raw) {
    Args args;
    for (const std::string &item : raw) {
        std::size_t eq = item.find('=');
        if (eq == std::string::npos) {
            throw CliError("SYNTAX");
        }
        std::string key = item.substr(0, eq);
        std::string value = item.substr(eq + 1);
        if (key.empty() || value.empty()) {
            throw CliError("SYNTAX");
        }
        for (char c : key) {
            if (!is_lower_alpha(c)) {
                throw CliError("SYNTAX");
            }
        }
        if (args.find(key) != args.end()) {
            throw CliError("DUP_ARG");
        }
        args[key] = value;
    }
    return args;
}

void check_keys(const Args &args, std::initializer_list<const char *> allowed) {
    for (const auto &pair : args) {
        bool known = false;
        for (const char *name : allowed) {
            if (pair.first == name) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw CliError("UNKNOWN_ARG");
        }
    }
}

bool has_key(const Args &args, const std::string &key) {
    return args.find(key) != args.end();
}

std::string require_arg(const Args &args, const std::string &key) {
    Args::const_iterator it = args.find(key);
    if (it == args.end()) {
        throw CliError("MISSING_ARG");
    }
    return it->second;
}

}  // namespace engine
