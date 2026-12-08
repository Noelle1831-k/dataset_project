#include "common.hpp"

#include <cctype>
#include <cerrno>
#include <cstdlib>

using namespace std;
using namespace engine;

const char *engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Range: return "RANGE";
        case Status::Limit: return "LIMIT";
        case Status::Dup: return "DUP_ID";
        case Status::BadId: return "BAD_ID";
        case Status::Syntax: return "SYNTAX";
        case Status::Ok: return nullptr;
    }
    return "ARG";
}

ParseResult engine::parse_line(const string &raw) {
    ParseResult result;
    istringstream stream(raw);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        return result;
    }
    result.line.command = tokens[0];
    for (char &ch : result.line.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &field = tokens[index];
        const size_t split_at = field.find('=');
        if (split_at == string::npos || split_at == 0 || split_at + 1 == field.size()) {
            result.status = Status::Syntax;
            return result;
        }
        string key = field.substr(0, split_at);
        string value = field.substr(split_at + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (result.line.args.count(key) != 0) {
            result.status = Status::BadArg;
            return result;
        }
        result.line.args.emplace(std::move(key), std::move(value));
    }
    return result;
}

Status engine::require_args(const Args &args,
                            initializer_list<const char *> allowed,
                            initializer_list<const char *> required) {
    for (const auto &entry : args) {
        bool found = false;
        for (const char *name : allowed) {
            if (entry.first == name) {
                found = true;
                break;
            }
        }
        if (!found) {
            return Status::BadArg;
        }
    }
    for (const char *name : required) {
        if (args.count(name) == 0) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

Status engine::parse_integer(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) {
        return Status::BadArg;
    }
    size_t offset = (text[0] == '+' || text[0] == '-') ? 1u : 0u;
    if (offset == text.size()) {
        return Status::BadArg;
    }
    for (size_t index = offset; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return Status::BadArg;
        }
    }
    errno = 0;
    char *end = nullptr;
    const long long parsed = strtoll(text.c_str(), &end, 10);
    if (errno != 0 || end == nullptr || *end != '\0') {
        return Status::BadArg;
    }
    if (parsed < low || parsed > high) {
        return Status::Range;
    }
    value = static_cast<i64>(parsed);
    return Status::Ok;
}

Status engine::parse_value(const string &text, i64 &value) {
    return parse_integer(text, VALUE_MIN, VALUE_MAX, value);
}

Status engine::parse_horizon(const string &text, int &value) {
    i64 parsed = 0;
    Status status = parse_integer(text, 1, HORIZON_MAX, parsed);
    if (status == Status::Ok) {
        value = static_cast<int>(parsed);
    }
    return status;
}

Status engine::parse_top(const string &text, int &value) {
    i64 parsed = 0;
    Status status = parse_integer(text, 1, TOP_MAX, parsed);
    if (status == Status::Ok) {
        value = static_cast<int>(parsed);
    }
    return status;
}

Status engine::parse_steps(const string &text, int &value) {
    i64 parsed = 0;
    Status status = parse_integer(text, 1, 4096, parsed);
    if (status == Status::Ok) {
        value = static_cast<int>(parsed);
    }
    return status;
}
