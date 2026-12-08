#include "common.hpp"
#include <sstream>
#include <cctype>

namespace engine {
using namespace std;

static bool valid_key(const string &key) {
    if (key.empty() || key.size() > 12) {
        return false;
    }
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < key.size(); ++i) {
        char ch = key[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

static bool valid_value(const string &value) {
    if (value.empty() || value.size() > 31) {
        return false;
    }
    size_t start = value[0] == '-' ? 1 : 0;
    if (start == value.size()) {
        return false;
    }
    for (size_t i = start; i < value.size(); ++i) {
        char ch = value[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
                  || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

LexResult lex_parse(const string &line, LexCommand &out) {
    out = LexCommand{};
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        out.blank = true;
        return LexResult::Blank;
    }
    for (char ch : tokens[0]) {
        if (ch < 'A' || ch > 'Z') {
            return LexResult::Syntax;
        }
    }
    out.command = tokens[0];
    if (tokens.size() > 8) {
        return LexResult::Syntax;
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        size_t split = tokens[i].find('=');
        if (split == string::npos) {
            return LexResult::Syntax;
        }
        string key = tokens[i].substr(0, split);
        string value = tokens[i].substr(split + 1);
        if (!valid_key(key) || !valid_value(value)
            || out.fields.count(key) != 0) {
            return LexResult::Syntax;
        }
        out.fields[key] = value;
    }
    return LexResult::Ok;
}

bool lex_require(const FieldMap &fields,
                 initializer_list<const char *> required,
                 initializer_list<const char *> optional) {
    for (const auto &entry : fields) {
        bool allowed = false;
        for (const char *key : required) {
            if (entry.first == key) {
                allowed = true;
            }
        }
        for (const char *key : optional) {
            if (entry.first == key) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    for (const char *key : required) {
        if (fields.count(key) == 0) {
            return false;
        }
    }
    return true;
}

const string *lex_get(const FieldMap &fields, const string &key) {
    auto found = fields.find(key);
    return found == fields.end() ? nullptr : &found->second;
}

bool lex_parse_int(const string &raw, i64 &value, i64 low, i64 high) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    i64 parsed = 0;
    for (char ch : raw) {
        parsed = parsed * 10 + static_cast<i64>(ch - '0');
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool lex_decode_int(const FieldMap &fields, const string &key,
                    i64 low, i64 high, i64 &value) {
    const string *raw = lex_get(fields, key);
    return raw != nullptr && lex_parse_int(*raw, value, low, high);
}
}
