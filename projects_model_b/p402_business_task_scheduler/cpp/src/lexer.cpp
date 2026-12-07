#include "common.hpp"

namespace engine {

std::string trim(const std::string &text) {
    std::size_t first = 0;
    while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) {
        ++first;
    }
    std::size_t last = text.size();
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) {
        --last;
    }
    return text.substr(first, last - first);
}

bool isIdChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool validWord(const std::string &raw, int limit) {
    if (raw.empty() || static_cast<int>(raw.size()) > limit) {
        return false;
    }
    for (char ch : raw) {
        if (!isIdChar(ch)) {
            return false;
        }
    }
    return true;
}

Lexed decodeLine(const std::string &line) {
    Lexed result;
    const std::string text = trim(line);
    if (text.empty()) {
        result.error = "EMPTY_LINE";
        return result;
    }
    if (static_cast<int>(text.size()) > MAX_LINE) {
        result.error = "SYNTAX";
        return result;
    }
    std::vector<std::string> parts;
    std::string current;
    for (char ch : text) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    const std::set<std::string> commands = {"REGISTER", "UPDATE", "ASSIGN", "PROGRESS",
                                            "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT"};
    if (!commands.count(parts[0])) {
        result.error = "SYNTAX";
        return result;
    }
    result.command = parts[0];
    std::set<std::string> seen;
    for (std::size_t index = 1; index < parts.size(); ++index) {
        const std::string &part = parts[index];
        const std::size_t equals = part.find('=');
        if (equals == std::string::npos || equals == 0 || part.find('=', equals + 1) != std::string::npos) {
            result.tokens.clear();
            result.command.clear();
            result.error = "ARG";
            return result;
        }
        const std::string key = part.substr(0, equals);
        if (seen.count(key)) {
            result.tokens.clear();
            result.command.clear();
            result.error = "ARG";
            return result;
        }
        seen.insert(key);
        result.tokens.push_back(Token{key, part.substr(equals + 1)});
    }
    return result;
}

std::map<std::string, std::string> tokenMap(const std::vector<Token> &tokens) {
    std::map<std::string, std::string> values;
    for (const Token &token : tokens) {
        values[token.key] = token.raw;
    }
    return values;
}

bool parseInteger(const std::string &raw, i64 low, i64 high, i64 &value) {
    if (raw.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        start = 1;
    }
    if (start >= raw.size() || raw.size() - start > 9) {
        return false;
    }
    i64 parsed = 0;
    for (std::size_t index = start; index < raw.size(); ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseId(const std::string &raw, int limit, std::string &value) {
    if (!validWord(raw, limit)) {
        return false;
    }
    value = raw;
    return true;
}

bool parseOwner(const std::string &raw, std::string &value) {
    return parseId(raw, 12, value);
}

bool parseStatus(const std::string &raw, std::string &value) {
    if (raw != "PENDING" && raw != "ACTIVE" && raw != "DONE") {
        return false;
    }
    value = raw;
    return true;
}

Status requireKeys(const std::map<std::string, std::string> &values,
                   const std::vector<std::string> &required,
                   const std::vector<std::string> &allowed) {
    for (const std::string &key : required) {
        if (!values.count(key)) {
            return Status::BadArg;
        }
    }
    for (const auto &entry : values) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

std::string errorCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        default: return "";
    }
}

}  // namespace engine
