#include "common.hpp"

using namespace std;
using namespace engine;

static string lex_trim(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(line[begin])) != 0) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

bool engine::lex_tokenize(const string &line, vector<string> &tokens) {
    tokens.clear();
    const string text = lex_trim(line);
    if (text.empty()) {
        return false;
    }
    size_t cursor = 0;
    while (cursor < text.size()) {
        while (cursor < text.size() &&
               std::isspace(static_cast<unsigned char>(text[cursor])) != 0) {
            cursor += 1;
        }
        size_t start = cursor;
        while (cursor < text.size() &&
               std::isspace(static_cast<unsigned char>(text[cursor])) == 0) {
            cursor += 1;
        }
        if (cursor > start) {
            tokens.push_back(text.substr(start, cursor - start));
        }
    }
    return !tokens.empty();
}

Status engine::lex_decode_int(const string &token, i64 &out) {
    size_t begin = 0;
    if (!token.empty() && token[0] == '-') {
        begin = 1;
    }
    const size_t digits = token.size() - begin;
    if (digits < 1 || digits > 10 || begin == token.size()) {
        return Status::BadArg;
    }
    for (size_t index = begin; index < token.size(); index += 1) {
        if (std::isdigit(static_cast<unsigned char>(token[index])) == 0) {
            return Status::BadArg;
        }
    }
    i64 value = 0;
    try {
        value = std::stoll(token);
    } catch (const std::exception &) {
        return Status::BadArg;
    }
    if (value < kValueMin || value > kValueMax) {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

bool engine::lex_valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::lex_valid_label(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (char ch : token) {
        const bool upper = ch >= 'A' && ch <= 'Z';
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!upper && !lower && !digit && ch != '_' && ch != '.' && ch != ':' &&
            ch != '-') {
            return false;
        }
    }
    return true;
}
