#include "common.hpp"

namespace engine {

namespace {

std::string upper_copy(const std::string &raw) {
    std::string out = raw;
    for (char &ch : out) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

std::string lower_copy(const std::string &raw) {
    std::string out = raw;
    for (char &ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

bool token_charset(const std::string &raw, std::size_t max_len, const char *extra) {
    if (raw.empty() || raw.size() > max_len) {
        return false;
    }
    for (char ch : raw) {
        if (ch == '\0') {
            return false;
        }
        if (std::isalnum(static_cast<unsigned char>(ch)) != 0) {
            continue;
        }
        if (std::strchr(extra, ch) != nullptr) {
            continue;
        }
        return false;
    }
    return true;
}

}  // namespace

bool Args::has(const std::string &key) const {
    for (const auto &kv : pairs) {
        if (kv.first == key) {
            return true;
        }
    }
    return false;
}

const std::string &Args::get(const std::string &key) const {
    for (const auto &kv : pairs) {
        if (kv.first == key) {
            return kv.second;
        }
    }
    throw CliError{"MISSING_ARG"};
}

ParsedLine lex_parse(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : line) {
        if (std::isspace(static_cast<unsigned char>(ch)) != 0) {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    if (parts.empty()) {
        throw CliError{"EMPTY"};
    }
    if (parts[0].size() > static_cast<std::size_t>(LEX_CMD_MAX)) {
        throw CliError{"BAD_TOKEN"};
    }
    ParsedLine parsed;
    parsed.cmd = upper_copy(parts[0]);
    for (std::size_t i = 1; i < parts.size(); ++i) {
        const std::string &part = parts[i];
        if (part.size() > static_cast<std::size_t>(LEX_VALUE_MAX + 17)) {
            throw CliError{"BAD_ARG"};
        }
        std::size_t eq = part.find('=');
        if (eq == std::string::npos) {
            throw CliError{"SYNTAX"};
        }
        std::string key = part.substr(0, eq);
        std::string val = part.substr(eq + 1);
        if (key.empty() || val.empty() || key.size() > 16) {
            throw CliError{"SYNTAX"};
        }
        parsed.args.pairs.emplace_back(lower_copy(key), val);
        if (parsed.args.pairs.size() > static_cast<std::size_t>(LEX_ARG_MAX)) {
            throw CliError{"BAD_ARG"};
        }
    }
    return parsed;
}

Args lex_collect(const Args &raw, std::initializer_list<const char *> allowed) {
    Args out;
    for (const auto &kv : raw.pairs) {
        bool known = false;
        for (const char *key : allowed) {
            if (kv.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw CliError{"BAD_ARG"};
        }
        if (out.has(kv.first)) {
            throw CliError{"BAD_ARG"};
        }
        out.pairs.push_back(kv);
    }
    return out;
}

void lex_require(const Args &args, std::initializer_list<const char *> keys) {
    for (const char *key : keys) {
        if (!args.has(key)) {
            throw CliError{"MISSING_ARG"};
        }
    }
}

i64 lex_int(const std::string &raw, i64 lo, i64 hi) {
    std::size_t pos = 0;
    bool negative = false;
    if (!raw.empty() && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        pos = 1;
    }
    if (raw.empty() || raw.size() - pos < 1 || raw.size() - pos > 12) {
        throw CliError{"BAD_INT"};
    }
    i64 value = 0;
    for (std::size_t i = pos; i < raw.size(); ++i) {
        if (std::isdigit(static_cast<unsigned char>(raw[i])) == 0) {
            throw CliError{"BAD_INT"};
        }
        value = value * 10 + static_cast<i64>(raw[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        throw CliError{"RANGE"};
    }
    return value;
}

std::string lex_id(const std::string &raw) {
    if (!token_charset(raw, 24, "_-")) {
        throw CliError{"BAD_TOKEN"};
    }
    return raw;
}

std::string lex_title(const std::string &raw) {
    if (!token_charset(raw, 40, "_.:-")) {
        throw CliError{"BAD_TOKEN"};
    }
    return raw;
}

}  // namespace engine
