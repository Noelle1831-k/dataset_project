#include "common.hpp"

using namespace std;
using namespace engine;

static bool all_upper_letters(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalpha(byte) || !isupper(byte)) {
            return false;
        }
    }
    return true;
}

LexResult engine::lex_split_line(const string &line) {
    LexResult result;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        result.tokens.push_back(token);
    }
    if (result.tokens.empty() || !all_upper_letters(result.tokens[0])) {
        result.tokens.clear();
        result.code = "BAD_SYNTAX";
    }
    return result;
}

FieldResult engine::lex_parse_fields(
    const vector<string> &tokens, initializer_list<const char *> allowed) {
    FieldResult result;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 ||
            equals + 1 >= token.size() ||
            token.find('=', equals + 1) != string::npos) {
            result.code = "BAD_FIELD";
            return result;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        bool known = false;
        for (const char *item : allowed) {
            if (key == item) {
                known = true;
                break;
            }
        }
        if (!known) {
            result.code = "BAD_FIELD";
            return result;
        }
        if (result.fields.has(key)) {
            result.code = "DUP_FIELD";
            return result;
        }
        result.fields.values[key] = value;
    }
    return result;
}

IntResult engine::lex_parse_integer(const string &text, i64 low, i64 high) {
    IntResult result;
    size_t start = 0;
    bool negative = false;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        result.code = "BAD_INT";
        return result;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            result.code = "BAD_INT";
            return result;
        }
    }
    if (text.size() - start > 12) {
        result.code = "OUT_OF_RANGE";
        return result;
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        value = value * 10 + (text[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        result.code = "OUT_OF_RANGE";
        return result;
    }
    result.value = value;
    return result;
}

TextResult engine::lex_parse_choice(
    const string &text, initializer_list<const char *> choices) {
    TextResult result;
    for (const char *choice : choices) {
        if (text == choice) {
            result.value = text;
            return result;
        }
    }
    result.code = "BAD_VALUE";
    return result;
}
