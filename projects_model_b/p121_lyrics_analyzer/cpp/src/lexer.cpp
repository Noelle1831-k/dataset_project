#include "common.hpp"

using namespace std;
using namespace engine;

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

string engine::trim(const string &text) {
    size_t start = 0;
    size_t end = text.size();
    while (start < end && is_space(text[start])) {
        ++start;
    }
    while (end > start && is_space(text[end - 1])) {
        --end;
    }
    return text.substr(start, end - start);
}

string engine::lower_text(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'A' && out[i] <= 'Z') {
            out[i] = static_cast<char>(out[i] - 'A' + 'a');
        }
    }
    return out;
}

string engine::upper_text(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

Line engine::split_command(const string &line) {
    string body = trim(line);
    if (body.empty()) {
        return {true, "", ""};
    }
    size_t cut = body.size();
    for (size_t i = 0; i < body.size(); ++i) {
        if (body[i] == ' ' || body[i] == '\t') {
            cut = i;
            break;
        }
    }
    Line result;
    result.empty = false;
    result.command = upper_text(body.substr(0, cut));
    result.rest = cut < body.size() ? trim(body.substr(cut)) : "";
    return result;
}

Pair engine::take_pair(const string &rest) {
    string body = trim(rest);
    if (body.empty()) {
        throw EngineError("MISSING_ARG");
    }
    size_t cut = body.size();
    for (size_t i = 0; i < body.size(); ++i) {
        if (body[i] == ' ' || body[i] == '\t') {
            cut = i;
            break;
        }
    }
    string token = body.substr(0, cut);
    string remainder = cut < body.size() ? trim(body.substr(cut)) : "";
    size_t eq = token.find('=');
    if (eq == string::npos) {
        throw EngineError("BAD_ARG");
    }
    string key = token.substr(0, eq);
    string value = token.substr(eq + 1);
    if (key.empty() || value.empty()) {
        throw EngineError("MISSING_ARG");
    }
    return {lower_text(key), value, remainder};
}

Pairs engine::split_pairs(const string &rest) {
    string body = trim(rest);
    if (body.empty()) {
        throw EngineError("MISSING_ARG");
    }
    Pairs pairs;
    size_t index = 0;
    while (index < body.size()) {
        while (index < body.size() && is_space(body[index])) {
            ++index;
        }
        size_t start = index;
        while (index < body.size() && !is_space(body[index])) {
            ++index;
        }
        if (index == start) {
            break;
        }
        string token = body.substr(start, index - start);
        size_t eq = token.find('=');
        if (eq == string::npos) {
            throw EngineError("BAD_ARG");
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (key.empty() || value.empty()) {
            throw EngineError("MISSING_ARG");
        }
        pairs[lower_text(key)] = value;
    }
    return pairs;
}

i64 engine::parse_int(const string &text) {
    if (text.empty()) {
        throw EngineError("BAD_ARG");
    }
    size_t start = 0;
    i64 sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        throw EngineError("BAD_ARG");
    }
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        if (!is_digit(text[i])) {
            throw EngineError("BAD_ARG");
        }
        value = value * 10 + (text[i] - '0');
        if (value > 100000000) {
            throw EngineError("BAD_ARG");
        }
    }
    return sign * value;
}

Status engine::decode_int(const string &text, i64 &out) {
    try {
        out = parse_int(text);
        return Status::Ok;
    } catch (const EngineError &) {
        return Status::BadArg;
    }
}

void engine::tokenize_words(const string &text, vector<string> &tokens, i64 &letters) {
    string buffer;
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (is_letter(ch)) {
            if (ch >= 'A' && ch <= 'Z') {
                ch = static_cast<char>(ch - 'A' + 'a');
            }
            buffer.push_back(ch);
        } else if (!buffer.empty()) {
            tokens.push_back(buffer);
            letters += static_cast<i64>(buffer.size());
            buffer.clear();
        }
    }
    if (!buffer.empty()) {
        tokens.push_back(buffer);
        letters += static_cast<i64>(buffer.size());
    }
}
