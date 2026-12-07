#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool all_digits(const string &body) {
    if (body.empty()) {
        return false;
    }
    for (char ch : body) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

}  // namespace

Lexed engine::lex_split(const string &line) {
    Lexed out;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        string token = line.substr(start, index - start);
        if (out.cmd.empty()) {
            out.cmd = token;
            for (char &ch : out.cmd) {
                ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            }
            for (char ch : out.cmd) {
                if (!isalpha(static_cast<unsigned char>(ch))) {
                    throw LexError{Status::Syntax, ""};
                }
            }
            continue;
        }
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) {
            throw LexError{Status::Syntax, ""};
        }
        string key = token.substr(0, at);
        string raw = token.substr(at + 1);
        string lowered = key;
        for (char &ch : lowered) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key != lowered || lex_has(out, key)) {
            throw LexError{Status::Syntax, ""};
        }
        out.fields.push_back(Field{key, raw});
    }
    if (out.cmd.empty() || out.fields.size() > 12) {
        throw LexError{Status::Syntax, ""};
    }
    return out;
}

i64 engine::lex_int(const string &raw, i64 low, i64 high, const string &field) {
    size_t start = (!raw.empty() && raw[0] == '-') ? 1 : 0;
    if (!all_digits(raw.substr(start))) {
        throw LexError{Status::BadArg, "field=" + field};
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const exception &) {
        throw LexError{Status::BadArg, "field=" + field};
    }
    if (value < low || value > high) {
        throw LexError{Status::BadArg, "field=" + field};
    }
    return value;
}

string engine::lex_label(const string &raw, const string &field) {
    if (raw.empty() || raw.size() > 16) {
        throw LexError{Status::BadArg, "field=" + field};
    }
    for (char ch : raw) {
        bool ok = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
        if (!ok) {
            throw LexError{Status::BadArg, "field=" + field};
        }
    }
    return raw;
}

bool engine::lex_has(const Lexed &lexed, const string &key) {
    for (const Field &field : lexed.fields) {
        if (field.key == key) {
            return true;
        }
    }
    return false;
}

const string *engine::lex_optional(const Lexed &lexed, const string &key) {
    for (const Field &field : lexed.fields) {
        if (field.key == key) {
            return &field.value;
        }
    }
    return nullptr;
}

string engine::lex_take(const Lexed &lexed, const string &key) {
    const string *value = lex_optional(lexed, key);
    if (value == nullptr) {
        throw LexError{Status::Syntax, ""};
    }
    return *value;
}

void engine::lex_check_keys(const Lexed &lexed, const vector<string> &allowed) {
    for (const Field &field : lexed.fields) {
        if (find(allowed.begin(), allowed.end(), field.key) == allowed.end()) {
            throw LexError{Status::Syntax, ""};
        }
    }
}

string engine::lex_render(const LexError &error) {
    string code;
    switch (error.code) {
        case Status::BadArg: code = "ERR BAD_ARG"; break;
        case Status::NotFound: code = "ERR NO_ID"; break;
        case Status::Duplicate: code = "ERR DUP_ID"; break;
        case Status::Range: code = "ERR RANGE"; break;
        case Status::Unknown: code = "ERR UNKNOWN_CMD"; break;
        default: code = "ERR SYNTAX"; break;
    }
    return error.detail.empty() ? code : code + " " + error.detail;
}
