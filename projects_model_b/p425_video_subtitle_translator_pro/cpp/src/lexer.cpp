#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool ascii_alnum(char ch) {
    return ascii_alpha(ch) || ascii_digit(ch);
}

bool allowed_id_char(char ch) {
    return ascii_alnum(ch) || ch == '_' || ch == '-';
}

} // namespace

string engine::trim(const string &text) {
    const string whitespace = " \t\r\n\f\v";
    const size_t first = text.find_first_not_of(whitespace);
    if (first == string::npos) {
        return "";
    }
    const size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

bool engine::parse_uint(const string &text, i64 maximum, i64 &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    i64 accumulated = 0;
    for (char ch : text) {
        if (!ascii_digit(ch)) {
            return false;
        }
        accumulated = accumulated * 10 + (ch - '0');
        if (accumulated > maximum) {
            return false;
        }
    }
    value = accumulated;
    return true;
}

bool engine::parse_id(const string &text, string &value) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!allowed_id_char(ch)) {
            return false;
        }
    }
    value = text;
    return true;
}

bool engine::parse_lang(const string &text, string &value) {
    if (text.size() != 2 || !(text[0] >= 'A' && text[0] <= 'Z') ||
        !(text[1] >= 'A' && text[1] <= 'Z')) {
        return false;
    }
    value = text;
    return true;
}

Parsed engine::parse_line(const string &text) {
    Parsed parsed;
    const string stripped = trim(text);
    if (stripped.empty()) {
        return parsed;
    }
    istringstream stream(stripped);
    stream >> parsed.command;
    string token;
    while (stream >> token) {
        const size_t equal_at = token.find('=');
        if (equal_at == string::npos || token.find('=', equal_at + 1) != string::npos) {
            parsed.error = "SYNTAX";
            parsed.args.clear();
            return parsed;
        }
        string key = token.substr(0, equal_at);
        const string value = token.substr(equal_at + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || value.empty() || parsed.args.count(key) != 0) {
            parsed.error = "ARG";
            parsed.args.clear();
            return parsed;
        }
        parsed.args.emplace(std::move(key), value);
    }
    return parsed;
}

bool engine::require_keys(const Parsed &parsed, initializer_list<const char *> keys) {
    for (const char *key : keys) {
        if (parsed.args.count(string(key)) == 0) {
            return false;
        }
    }
    return true;
}

bool engine::reject_extra(const Parsed &parsed, initializer_list<const char *> keys) {
    for (const auto &item : parsed.args) {
        bool found = false;
        for (const char *key : keys) {
            if (item.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return true;
        }
    }
    return false;
}
