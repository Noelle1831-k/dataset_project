#include "common.hpp"
using namespace std;

namespace engine {

vector<string> lex_tokenize(const string& line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r')) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t' && line[index] != '\r') {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool lex_split_fields(const vector<string>& tokens, Fields& fields) {
    fields.clear();
    for (const string& token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            return false;
        }
        string key = token.substr(0, at);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (fields.count(key) != 0) {
            return false;
        }
        fields[key] = token.substr(at + 1);
    }
    return true;
}

bool lex_parse_int(const string& text, i64& value) {
    size_t index = 0;
    while (index < text.size() && (text[index] == ' ' || text[index] == '\t')) {
        ++index;
    }
    i64 sign = 1;
    if (index < text.size() && (text[index] == '+' || text[index] == '-')) {
        if (text[index] == '-') {
            sign = -1;
        }
        ++index;
    }
    if (index >= text.size()) {
        return false;
    }
    i64 magnitude = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (magnitude > (LLONG_MAX - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = sign * magnitude;
    return true;
}

bool lex_bounded(const string& text, i64 low, i64 high, i64& value) {
    i64 parsed = 0;
    if (!lex_parse_int(text, parsed) || parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool lex_require_keys(const Fields& fields, const vector<string>& required,
                      const vector<string>& optional) {
    for (const auto& item : fields) {
        bool allowed = false;
        for (const string& key : required) {
            if (item.first == key) {
                allowed = true;
            }
        }
        for (const string& key : optional) {
            if (item.first == key) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    for (const string& key : required) {
        if (fields.count(key) == 0) {
            return false;
        }
    }
    return true;
}

bool lex_valid_token(const string& text, size_t limit, const string& extra) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        bool plain = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!plain && extra.find(ch) == string::npos) {
            return false;
        }
    }
    return true;
}
}  // namespace engine
