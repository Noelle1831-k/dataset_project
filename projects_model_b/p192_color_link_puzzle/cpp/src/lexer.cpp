#include "common.hpp"

using namespace std;
using namespace engine;

static i64 decode_i64(const string &raw) {
    size_t start = raw.empty() ? 1 : 0;
    if (!raw.empty() && raw[0] == '-') start = 1;
    if (start >= raw.size()) throw CliError{"ARG"};
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) throw CliError{"ARG"};
    }
    try {
        size_t used = 0;
        long long value = stoll(raw, &used);
        if (used != raw.size()) throw CliError{"ARG"};
        return static_cast<i64>(value);
    } catch (const CliError &) {
        throw;
    } catch (...) {
        throw CliError{"ARG"};
    }
}

Parsed engine::lex_parse(const string &line) {
    istringstream input(line);
    string token;
    Parsed parsed;
    input >> token;
    for (char &ch : token) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    parsed.command = token;
    while (input >> token) {
        size_t cut = token.find('=');
        if (cut == string::npos) throw CliError{"SYNTAX"};
        string key = token.substr(0, cut);
        string raw = token.substr(cut + 1);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key.empty() || raw.empty()) throw CliError{"ARG"};
        if (lex_has(parsed, key)) throw CliError{"ARG"};
        parsed.pairs.push_back({key, raw});
    }
    return parsed;
}

bool engine::lex_has(const Parsed &parsed, const string &key) {
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == key) return true;
    }
    return false;
}

void engine::lex_ensure(const Parsed &parsed, initializer_list<const char *> allowed) {
    for (const Pair &pair : parsed.pairs) {
        bool known = false;
        for (const char *name : allowed) {
            if (pair.key == name) known = true;
        }
        if (!known) throw CliError{"ARG"};
    }
}

i64 engine::lex_get(const Parsed &parsed, const string &key, i64 fallback) {
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == key) return decode_i64(pair.value);
    }
    return fallback;
}

i64 engine::lex_required(const Parsed &parsed, const string &key) {
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == key) return decode_i64(pair.value);
    }
    throw CliError{"ARG"};
}

i64 engine::lex_range(i64 value, i64 low, i64 high) {
    if (value < low || value > high) throw CliError{"BOUNDS"};
    return value;
}

void engine::lex_no_args(const Parsed &parsed) {
    if (!parsed.pairs.empty()) throw CliError{"ARG"};
}
