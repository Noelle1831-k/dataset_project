#include "common.hpp"

#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

namespace engine {

namespace {

bool valid_token(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_key(const string &text) {
    if (text.empty() || !islower(static_cast<unsigned char>(text[0]))) {
        return false;
    }
    for (char ch : text) {
        if (!islower(static_cast<unsigned char>(ch)) &&
            !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_command(const string &text) {
    if (!valid_token(text)) {
        return false;
    }
    for (char ch : text) {
        if (isalpha(static_cast<unsigned char>(ch)) &&
            !isupper(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool lex_blank(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

Status lex_tokenize(const string &line, ParsedLine &parsed) {
    istringstream stream(line);
    vector<string> parts;
    string part;
    while (stream >> part) {
        parts.push_back(part);
    }
    if (parts.empty()) {
        return Status::Syntax;
    }
    parsed = ParsedLine{};
    parsed.command = parts[0];
    if (!valid_command(parsed.command)) {
        return Status::Syntax;
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &item = parts[index];
        size_t equals = 0;
        size_t split = string::npos;
        for (size_t pos = 0; pos < item.size(); ++pos) {
            if (item[pos] == '=') {
                ++equals;
                split = pos;
            }
        }
        if (equals != 1) {
            return Status::Syntax;
        }
        const string key = item.substr(0, split);
        const string value = item.substr(split + 1);
        if (!valid_key(key) || !valid_token(value)) {
            return Status::Syntax;
        }
        if (parsed.pairs.count(key) > 0) {
            return Status::BadArg;
        }
        parsed.pairs[key] = value;
    }
    return Status::Ok;
}

Status lex_decode_int(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) {
        return Status::BadArg;
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        ++index;
    }
    if (index >= text.size() || text.size() - index > 18) {
        return Status::BadArg;
    }
    i64 number = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return Status::BadArg;
        }
        number = number * 10 + (ch - '0');
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return Status::Range;
    }
    value = number;
    return Status::Ok;
}

Status lex_decode_enum(const string &text,
                       const vector<string> &allowed,
                       string &value) {
    for (const string &candidate : allowed) {
        if (text == candidate) {
            value = candidate;
            return Status::Ok;
        }
    }
    return Status::BadArg;
}

Status lex_check_keys(const map<string, string> &pairs,
                      const vector<string> &allowed) {
    for (const pair<const string, string> &entry : pairs) {
        bool found = false;
        for (const string &key : allowed) {
            if (entry.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

Status lex_require_keys(const map<string, string> &pairs,
                        const vector<string> &required) {
    for (const string &key : required) {
        if (pairs.count(key) == 0) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

bool lex_identifier(const string &value) {
    return value.size() >= 1 && value.size() <= 24 && valid_token(value);
}

}  // namespace engine
