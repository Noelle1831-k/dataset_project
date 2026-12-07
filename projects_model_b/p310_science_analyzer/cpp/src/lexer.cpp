#include "common.hpp"

namespace engine {

void fail(Status status) {
    throw EngineError(status);
}

std::string status_code(Status status) {
    switch (status) {
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Duplicate: return "DUPLICATE";
    case Status::Rollback: return "ROLLBACK";
    case Status::Syntax: return "SYNTAX";
    default: return "SYNTAX";
    }
}

static bool valid_token(const std::string &text, std::size_t maximum) {
    if (text.empty() || text.size() > maximum) return false;
    for (unsigned char ch : text) {
        if (!std::isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

ParseResult lex_parse_line(const std::string &line) {
    ParseResult result;
    std::size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        result.blank = true;
        return result;
    }
    std::size_t last = line.find_last_not_of(" \t\r\n");
    std::size_t cursor = first;
    while (cursor <= last && !std::isspace(static_cast<unsigned char>(line[cursor]))) {
        result.command.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(line[cursor]))));
        cursor += 1;
    }
    for (unsigned char ch : result.command) {
        if (!std::isalpha(ch)) fail(Status::Syntax);
    }
    while (cursor <= last) {
        while (cursor <= last && std::isspace(static_cast<unsigned char>(line[cursor]))) cursor += 1;
        if (cursor > last) break;
        std::size_t end = cursor;
        while (end <= last && !std::isspace(static_cast<unsigned char>(line[end]))) end += 1;
        std::string item = line.substr(cursor, end - cursor);
        std::size_t equal = item.find('=');
        if (equal == std::string::npos || equal == 0 || equal + 1 == item.size()) {
            fail(Status::Syntax);
        }
        std::string key = item.substr(0, equal);
        for (char &ch : key) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        if (result.pairs.count(key) != 0) fail(Status::Syntax);
        result.pairs[key] = item.substr(equal + 1);
        cursor = end;
    }
    return result;
}

i64 lex_parse_int(const std::string &raw, i64 low, i64 high) {
    if (raw.empty() || raw.size() > 12) fail(Status::BadArg);
    std::size_t index = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == raw.size()) fail(Status::BadArg);
    i64 magnitude = 0;
    for (; index < raw.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(raw[index]);
        if (!std::isdigit(ch)) fail(Status::BadArg);
        magnitude = magnitude * 10 + static_cast<i64>(ch - '0');
    }
    i64 value = negative ? -magnitude : magnitude;
    if (value < low || value > high) fail(Status::BadArg);
    return value;
}

std::string lex_parse_identifier(const std::string &raw, std::size_t maximum) {
    if (!valid_token(raw, maximum)) fail(Status::BadArg);
    return raw;
}

std::string lex_choice(const std::map<std::string, std::string> &pairs,
                       const std::string &key,
                       const std::vector<std::string> &choices,
                       const std::string &fallback) {
    auto found = pairs.find(key);
    if (found == pairs.end()) return fallback;
    if (std::find(choices.begin(), choices.end(), found->second) == choices.end()) {
        fail(Status::BadArg);
    }
    return found->second;
}

void lex_ensure_keys(const std::map<std::string, std::string> &pairs,
                     const std::vector<std::string> &required,
                     const std::vector<std::string> &optional) {
    for (const auto &entry : pairs) {
        bool known = std::find(required.begin(), required.end(), entry.first) != required.end() ||
                     std::find(optional.begin(), optional.end(), entry.first) != optional.end();
        if (!known) fail(Status::BadArg);
    }
    for (const auto &key : required) {
        if (pairs.count(key) == 0) fail(Status::BadArg);
    }
}

}  // namespace engine
