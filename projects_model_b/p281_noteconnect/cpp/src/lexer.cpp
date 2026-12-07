#include "common.hpp"

using namespace std;
using namespace engine;

string engine::trim_copy(const string& line) {
    size_t begin = 0;
    while (begin < line.size() &&
           std::isspace(static_cast<unsigned char>(line[begin])) != 0) {
        ++begin;
    }
    size_t end = line.size();
    while (end > begin &&
           std::isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        --end;
    }
    return line.substr(begin, end - begin);
}

Tokens engine::lex_line(const string& line) {
    Tokens result;
    istringstream stream(trim_copy(line));
    string token;
    while (stream >> token) {
        if (token.size() > 32) {
            result.status = Status::BadArg;
            return result;
        }
        result.items.push_back(token);
    }
    if (result.items.empty() || result.items.size() > 8) {
        result.status = Status::Syntax;
    }
    return result;
}

bool engine::valid_name(const string& token, size_t limit) {
    if (token.empty() || token.size() > limit) {
        return false;
    }
    for (char raw : token) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (ch >= 128) {
            return false;
        }
        if (std::isalnum(ch) == 0 && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

Status engine::parse_uint(const string& token, i64 low, i64 high, i64& value) {
    if (token.empty()) {
        return Status::BadArg;
    }
    i64 parsed = 0;
    for (char raw : token) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (std::isdigit(ch) == 0) {
            return Status::BadArg;
        }
        parsed = parsed * 10 + static_cast<i64>(ch - '0');
        if (parsed > high) {
            return Status::BadArg;
        }
    }
    if (parsed < low) {
        return Status::BadArg;
    }
    value = parsed;
    return Status::Ok;
}

bool engine::arity_is(const Tokens& tokens, size_t expected) {
    return tokens.items.size() == expected;
}

string engine::command_name(const Tokens& tokens) {
    string command = tokens.items.empty() ? string() : tokens.items.front();
    for (char& ch : command) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return command;
}
