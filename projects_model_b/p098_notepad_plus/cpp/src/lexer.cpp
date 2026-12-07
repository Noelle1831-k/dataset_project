#include "common.hpp"

namespace engine {

ParsedLine lex_parse_line(const std::string &line) {
    ParsedLine result;
    std::istringstream stream(line);
    std::string token;
    if (!(stream >> token)) {
        result.code = "SYNTAX";
        return result;
    }
    result.verb = token;
    for (char &ch : result.verb) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    while (stream >> token) {
        std::size_t at = token.find('=');
        if (at == std::string::npos || at == 0) {
            result.code = "SYNTAX";
            return result;
        }
        std::string key = token.substr(0, at);
        if (result.args.values.count(key) != 0) {
            result.code = "SYNTAX";
            return result;
        }
        result.args.values[key] = token.substr(at + 1);
    }
    result.ok = true;
    result.code = "";
    return result;
}

bool lex_parse_int(const std::string &value, i64 low, i64 high, i64 &out) {
    if (value.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (value[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start == value.size() || value.size() - start > 12) {
        return false;
    }
    i64 number = 0;
    for (std::size_t index = start; index < value.size(); ++index) {
        if (value[index] < '0' || value[index] > '9') {
            return false;
        }
        number = number * 10 + (value[index] - '0');
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    out = number;
    return true;
}

bool lex_clean_keys(const Args &args, std::initializer_list<const char *> allowed) {
    for (const auto &item : args.values) {
        bool found = false;
        for (const char *name : allowed) {
            if (item.first == name) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool lex_require(const Args &args, std::initializer_list<const char *> names) {
    for (const char *name : names) {
        auto item = args.values.find(name);
        if (item == args.values.end() || item->second.empty()) {
            return false;
        }
    }
    return true;
}

const std::string *lex_get(const Args &args, const std::string &key) {
    auto item = args.values.find(key);
    return item == args.values.end() ? nullptr : &item->second;
}

std::string lex_decode(const std::string &raw) {
    std::string result = raw;
    for (char &ch : result) {
        if (ch == '_') {
            ch = ' ';
        } else if (ch == '~') {
            ch = '\n';
        }
    }
    return result;
}

bool lex_text_ok(const std::string &raw) {
    if (raw.size() > 240) {
        return false;
    }
    for (unsigned char ch : raw) {
        if (ch < 32 || ch > 126) {
            return false;
        }
    }
    return true;
}

bool lex_theme_ok(const std::string &value) {
    return value == "light" || value == "dark" || value == "solar" || value == "mono";
}

bool lex_status_ok(const std::string &value) {
    return value == "active" || value == "archived";
}

static bool ascii_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool lex_id_ok(const std::string &value) {
    if (value.empty() || value.size() > 12 || !ascii_alpha(value[0])) {
        return false;
    }
    for (char ch : value) {
        if (!ascii_alpha(ch) && !ascii_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_title_ok(const std::string &value) {
    if (value.empty() || value.size() > 24) {
        return false;
    }
    for (char ch : value) {
        if (!ascii_alpha(ch) && !ascii_digit(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

}  // namespace engine
