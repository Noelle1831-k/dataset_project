#include "common.hpp"

#include <initializer_list>
#include <set>

using namespace std;
using namespace engine;

namespace {
const set<string> &commands() {
    static const set<string> values = {
        "INIT", "PLACE", "REMOVE", "ROLLBACK", "LEADERBOARD", "INSPECT", "EXIT", "QUIT"
    };
    return values;
}

bool parse_integer(const string &raw, i64 &value) {
    if (raw.empty()) {
        return false;
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        return false;
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            return false;
        }
    }
    try {
        value = stoll(raw);
    } catch (const out_of_range &) {
        throw CliError("RANGE");
    }
    return true;
}
} // namespace

ParsedLine engine::parse_line(const string &line) {
    ParsedLine result;
    string token;
    bool first = true;
    size_t cursor = 0;
    while (cursor < line.size()) {
        while (cursor < line.size() && isspace(static_cast<unsigned char>(line[cursor]))) {
            ++cursor;
        }
        if (cursor >= line.size()) {
            break;
        }
        size_t end = cursor;
        while (end < line.size() && !isspace(static_cast<unsigned char>(line[end]))) {
            ++end;
        }
        token = line.substr(cursor, end - cursor);
        cursor = end;
        if (first) {
            for (char &ch : token) {
                ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            }
            if (commands().count(token) == 0) {
                throw CliError("CMD");
            }
            result.command = token;
            first = false;
            continue;
        }
        const size_t equal_at = token.find('=');
        if (equal_at == string::npos || equal_at == 0 || equal_at + 1 == token.size()) {
            throw CliError("SYNTAX");
        }
        const string key = token.substr(0, equal_at);
        const string value = token.substr(equal_at + 1);
        if (result.fields.count(key) != 0) {
            throw CliError("SYNTAX");
        }
        result.fields[key] = value;
    }
    return result;
}

bool engine::has_field(const ParsedLine &line, const string &key) {
    return line.fields.count(key) != 0;
}

i64 engine::decode_int(const ParsedLine &line, const string &key, bool required, i64 fallback) {
    const auto found = line.fields.find(key);
    if (found == line.fields.end()) {
        if (!required) {
            return fallback;
        }
        throw CliError("ARG");
    }
    i64 value = 0;
    if (!parse_integer(found->second, value)) {
        throw CliError("TYPE");
    }
    return value;
}

void engine::allow_only(const ParsedLine &line, initializer_list<const char *> allowed) {
    for (const auto &entry : line.fields) {
        bool known = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw CliError("ARG");
        }
    }
}

void engine::require_keys(const ParsedLine &line, initializer_list<const char *> required) {
    for (const char *key : required) {
        if (line.fields.count(key) == 0) {
            throw CliError("ARG");
        }
    }
}

void engine::in_range(i64 value, i64 low, i64 high) {
    if (value < low || value > high) {
        throw CliError("RANGE");
    }
}
