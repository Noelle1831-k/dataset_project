#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>

using namespace std;

namespace engine {
namespace {

string trimmed(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin])) != 0) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1])) != 0) {
        --end;
    }
    return raw.substr(begin, end - begin);
}

vector<string> split_fields(const string &text) {
    vector<string> chunks;
    size_t index = 0;
    while (index < text.size()) {
        while (index < text.size() &&
               isspace(static_cast<unsigned char>(text[index])) != 0) {
            ++index;
        }
        if (index >= text.size()) {
            break;
        }
        size_t stop = index;
        while (stop < text.size() &&
               isspace(static_cast<unsigned char>(text[stop])) == 0) {
            ++stop;
        }
        chunks.push_back(text.substr(index, stop - index));
        index = stop;
    }
    return chunks;
}

bool valid_command(const string &command) {
    if (command.empty() || command.size() > 15) {
        return false;
    }
    for (char letter : command) {
        if (isalnum(static_cast<unsigned char>(letter)) == 0) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool lex_parse_line(const string &raw, LexLine *out) {
    if (raw.size() > 512) {
        throw runtime_error("BAD_SYNTAX");
    }
    const string text = trimmed(raw);
    if (text.empty()) {
        return false;
    }
    vector<string> chunks = split_fields(text);
    if (chunks.size() > 9) {
        throw runtime_error("BAD_SYNTAX");
    }
    string command = chunks[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    if (!valid_command(command)) {
        throw runtime_error("BAD_SYNTAX");
    }
    out->command = command;
    out->args.clear();
    for (size_t index = 1; index < chunks.size(); ++index) {
        const string &chunk = chunks[index];
        if (count(chunk.begin(), chunk.end(), '=') != 1) {
            throw runtime_error("BAD_SYNTAX");
        }
        size_t mark = chunk.find('=');
        string key = chunk.substr(0, mark);
        string value = chunk.substr(mark + 1);
        if (key.empty() || value.empty() || key.size() > 12 || value.size() > 64) {
            throw runtime_error("BAD_SYNTAX");
        }
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
        for (char letter : key) {
            if (!((letter >= 'a' && letter <= 'z') || letter == '_')) {
                throw runtime_error("BAD_SYNTAX");
            }
        }
        for (const Arg &arg : out->args) {
            if (arg.key == key) {
                throw runtime_error("BAD_SYNTAX");
            }
        }
        out->args.push_back(Arg{key, value});
    }
    return true;
}

i64 lex_parse_integer(const string &text) {
    if (text.empty() || text.size() > 18) {
        throw runtime_error("BAD_VALUE");
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) {
        throw runtime_error("BAD_VALUE");
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        const char digit = text[index];
        if (digit < '0' || digit > '9') {
            throw runtime_error("BAD_VALUE");
        }
        value = value * 10 + (digit - '0');
    }
    return negative ? -value : value;
}

const string *lex_find(const LexLine &line, const string &key) {
    for (const Arg &arg : line.args) {
        if (arg.key == key) {
            return &arg.value;
        }
    }
    return nullptr;
}

i64 lex_require_int(const LexLine &line, const string &key, i64 low, i64 high) {
    const string *value = lex_find(line, key);
    if (value == nullptr) {
        throw runtime_error("BAD_ARG");
    }
    const i64 number = lex_parse_integer(*value);
    if (number < low || number > high) {
        throw runtime_error("BAD_VALUE");
    }
    return number;
}

i64 lex_optional_int(const LexLine &line, const string &key, i64 low, i64 high,
                     i64 fallback) {
    const string *value = lex_find(line, key);
    if (value == nullptr) {
        return fallback;
    }
    const i64 number = lex_parse_integer(*value);
    if (number < low || number > high) {
        throw runtime_error("BAD_VALUE");
    }
    return number;
}

string lex_require_text(const LexLine &line, const string &key, size_t limit) {
    const string *value = lex_find(line, key);
    if (value == nullptr || value->empty() || value->size() > limit) {
        throw runtime_error("BAD_ARG");
    }
    return *value;
}

string lex_optional_text(const LexLine &line, const string &key,
                         const string &fallback, size_t limit) {
    const string *value = lex_find(line, key);
    if (value == nullptr) {
        return fallback;
    }
    if (value->empty() || value->size() > limit) {
        throw runtime_error("BAD_ARG");
    }
    return *value;
}

void lex_ensure_keys(const LexLine &line, initializer_list<const char *> allowed) {
    for (const Arg &arg : line.args) {
        bool known = false;
        for (const char *name : allowed) {
            if (arg.key == name) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw runtime_error("BAD_ARG");
        }
    }
}

void lex_require_no_args(const LexLine &line) {
    if (!line.args.empty()) {
        throw runtime_error("BAD_ARG");
    }
}

}  // namespace engine
