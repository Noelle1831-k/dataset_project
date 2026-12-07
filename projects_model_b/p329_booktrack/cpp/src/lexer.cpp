#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimText(const string &raw) {
    size_t begin = 0;
    while (begin < raw.size() && isspace(static_cast<unsigned char>(raw[begin]))) {
        ++begin;
    }
    size_t end = raw.size();
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        --end;
    }
    return raw.substr(begin, end - begin);
}

bool alphaText(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!isalpha(static_cast<unsigned char>(ch)) || static_cast<unsigned char>(ch) > 127) {
            return false;
        }
    }
    return true;
}

bool valueText(const string &text) {
    for (char ch : text) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (isalnum(code) || ch == '_' || ch == '-' || ch == '.' || ch == ':') {
            continue;
        }
        return false;
    }
    return true;
}

}  // namespace

Status engine::lex_parse(const string &raw, ParsedLine &line) {
    string text = trimText(raw);
    line.command.clear();
    line.args.clear();
    if (text.empty()) {
        return Status::Empty;
    }
    size_t start = 0;
    vector<string> parts;
    while (start < text.size()) {
        while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
            ++start;
        }
        size_t stop = start;
        while (stop < text.size() && !isspace(static_cast<unsigned char>(text[stop]))) {
            ++stop;
        }
        if (stop > start) {
            parts.push_back(text.substr(start, stop - start));
        }
        start = stop;
        if (parts.size() > 10) {
            return Status::Syntax;
        }
    }
    if (parts.empty() || parts[0].size() > 15 || !alphaText(parts[0])) {
        return Status::Syntax;
    }
    line.command = parts[0];
    for (size_t i = 0; i < line.command.size(); ++i) {
        line.command[i] = static_cast<char>(toupper(static_cast<unsigned char>(line.command[i])));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t equal = parts[index].find('=');
        if (equal == string::npos || equal == 0) {
            return Status::Syntax;
        }
        string key = parts[index].substr(0, equal);
        string value = parts[index].substr(equal + 1);
        if (key.size() > 15 || !alphaText(key) || value.empty() ||
            value.size() > 79 || !valueText(value)) {
            return Status::Syntax;
        }
        if (!line.args.emplace(key, value).second) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

const string *engine::lex_get(const ParsedLine &line, const string &key) {
    auto found = line.args.find(key);
    if (found == line.args.end()) {
        return nullptr;
    }
    return &found->second;
}

Status engine::lex_int(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) {
        return Status::Range;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) {
        return Status::Range;
    }
    i64 parsed = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return Status::Range;
        }
        int digit = ch - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return Status::Range;
        }
        parsed = parsed * 10 + digit;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return Status::Range;
    }
    value = parsed;
    return Status::Ok;
}

Status engine::lex_choice(const string &text, initializer_list<const char *> choices,
                          string &selected, Status failure) {
    for (const char *choice : choices) {
        if (text == choice) {
            selected = text;
            return Status::Ok;
        }
    }
    return failure;
}
