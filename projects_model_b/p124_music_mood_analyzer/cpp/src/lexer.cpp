#include "common.hpp"

using namespace std;

namespace engine {

namespace {
bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}
}  // namespace

bool decode_int_text(const string &text, i64 &out) {
    if (text.empty() || text.size() > 13) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    i64 value = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        if (!ascii_digit(text[i])) {
            return false;
        }
        value = value * 10 + static_cast<i64>(text[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool to_pairs(const vector<string> &tokens, Args &out) {
    out.clear();
    for (const string &token : tokens) {
        std::size_t eq = token.find('=');
        if (eq == string::npos) {
            return false;
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (key.empty() || value.empty() || out.count(key) > 0) {
            return false;
        }
        out[key] = value;
    }
    return true;
}

bool reject_unknown(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        bool known = false;
        for (const string &name : allowed) {
            if (name == entry.first) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool has_key(const Args &args, const string &name) {
    return args.find(name) != args.end();
}

IntField read_int(const Args &args, const string &name, i64 lo, i64 hi, bool required) {
    IntField field;
    if (!has_key(args, name)) {
        field.ok = !required;
        return field;
    }
    field.present = true;
    i64 value = 0;
    if (!decode_int_text(args.at(name), value) || value < lo || value > hi) {
        return field;
    }
    field.ok = true;
    field.value = value;
    return field;
}

TokenField read_token(const Args &args, const string &name, const vector<string> &allowed,
                      bool required) {
    TokenField field;
    if (!has_key(args, name)) {
        field.ok = !required;
        return field;
    }
    field.present = true;
    const string &value = args.at(name);
    for (const string &candidate : allowed) {
        if (candidate == value) {
            field.ok = true;
            field.value = value;
            return field;
        }
    }
    return field;
}

bool validate_id(const string &value) {
    if (value.size() < 1 || value.size() > 24) {
        return false;
    }
    for (char ch : value) {
        if (!ascii_digit(ch) && !ascii_letter(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool is_blank(const string &line) {
    for (char ch : line) {
        if (!is_space(ch)) {
            return false;
        }
    }
    return true;
}

ParsedLine parse_command(const string &line) {
    ParsedLine parsed;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && is_space(line[pos])) {
            pos += 1;
        }
        std::size_t start = pos;
        while (pos < line.size() && !is_space(line[pos])) {
            pos += 1;
        }
        if (start < pos) {
            parsed.tokens.push_back(line.substr(start, pos - start));
        }
    }
    if (parsed.tokens.empty()) {
        return parsed;
    }
    parsed.verb = parsed.tokens.front();
    for (char &ch : parsed.verb) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    parsed.tokens.erase(parsed.tokens.begin());
    return parsed;
}

}  // namespace engine
