#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

namespace {
bool is_space_char(char ch) {
    return isspace(static_cast<unsigned char>(ch)) != 0;
}
}  // namespace

void lex_split(const string &text, vector<string> &tokens) {
    tokens.clear();
    string current;
    for (size_t i = 0; i < text.size(); ++i) {
        if (is_space_char(text[i])) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(text[i]);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
}

bool lex_decode_int(const string &raw, i64 &out) {
    if (raw.empty()) {
        return false;
    }
    bool negative = raw[0] == '-';
    size_t start = negative ? 1 : 0;
    size_t digits = raw.size() - start;
    if (digits == 0 || digits > 11) {
        return false;
    }
    i64 value = 0;
    for (size_t i = start; i < raw.size(); ++i) {
        char ch = raw[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }
    out = value;
    return true;
}

bool lex_is_role(const string &role) {
    return role == "TANK" || role == "HEALER" || role == "DPS" || role == "SUPPORT";
}

bool lex_valid_id(const string &raw) {
    if (raw.size() < 1 || raw.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < raw.size(); ++i) {
        char ch = raw[i];
        bool digit = ch >= '0' && ch <= '9';
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !letter && ch != '_') {
            return false;
        }
    }
    return true;
}

ParsedLine lex_parse_line(const string &text) {
    ParsedLine line;
    vector<string> tokens;
    lex_split(text, tokens);
    if (tokens.empty()) {
        return line;
    }
    line.cmd = tokens[0];
    if (line.cmd.find('=') != string::npos) {
        line.cmd.clear();
        line.error = "ERR SYNTAX bare command expected";
        return line;
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string &tok = tokens[i];
        size_t split = tok.find('=');
        if (split == string::npos) {
            line.error = "ERR SYNTAX arg=" + tok;
            return line;
        }
        string key = tok.substr(0, split);
        string value = tok.substr(split + 1);
        if (key.empty() || value.empty()) {
            line.error = "ERR SYNTAX arg=" + tok;
            return line;
        }
        for (size_t j = 0; j < line.args.size(); ++j) {
            if (line.args[j].key == key) {
                line.error = "ERR SYNTAX dup_key=" + key;
                return line;
            }
        }
        line.args.push_back(Arg{key, value});
    }
    return line;
}

const Arg *lex_find_arg(const ParsedLine &line, const string &key) {
    for (size_t i = 0; i < line.args.size(); ++i) {
        if (line.args[i].key == key) {
            return &line.args[i];
        }
    }
    return nullptr;
}

bool lex_check_keys(const ParsedLine &line, initializer_list<const char *> allowed, string &extra) {
    for (size_t i = 0; i < line.args.size(); ++i) {
        bool matched = false;
        for (const char *name : allowed) {
            if (line.args[i].key == name) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            extra = line.args[i].key;
            return false;
        }
    }
    return true;
}

bool lex_int_arg(const ParsedLine &line, const string &key, i64 &out) {
    const Arg *arg = lex_find_arg(line, key);
    if (arg == nullptr) {
        return false;
    }
    return lex_decode_int(arg->value, out);
}

bool lex_role_arg(const ParsedLine &line, string &role) {
    const Arg *arg = lex_find_arg(line, "role");
    if (arg == nullptr || !lex_is_role(arg->value)) {
        return false;
    }
    role = arg->value;
    return true;
}
}  // namespace engine
