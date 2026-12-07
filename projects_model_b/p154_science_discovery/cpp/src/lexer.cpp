#include "common.hpp"

namespace engine {
std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 24) return false;
    const char first = token[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) return false;
    for (size_t i = 1; i < token.size(); ++i) {
        const char ch = token[i];
        const bool word = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                          (ch >= '0' && ch <= '9') || ch == '_';
        if (!word) return false;
    }
    return true;
}

bool parseInteger(const std::string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size() || token.size() - start > 12) return false;
    i64 parsed = 0;
    for (size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') return false;
        parsed = parsed * 10 + (token[i] - '0');
    }
    if (start == 1) parsed = -parsed;
    if (parsed < low || parsed > high) return false;
    value = parsed;
    return true;
}

bool decodePairs(const std::vector<std::string> &tokens,
                 const std::vector<std::string> &allowed, Pairs &values) {
    values.clear();
    for (const std::string &token : tokens) {
        const size_t equals = token.find('=');
        if (equals == std::string::npos || token.find('=', equals + 1) != std::string::npos) return false;
        const std::string key = token.substr(0, equals);
        const std::string value = token.substr(equals + 1);
        if (value.empty() || std::find(allowed.begin(), allowed.end(), key) == allowed.end()) return false;
        if (values.find(key) != values.end()) return false;
        values[key] = value;
    }
    return true;
}

bool knownCommand(const std::string &command) {
    static const std::vector<std::string> commands = {
        "REGISTER", "RUN", "UPDATE", "REMOVE", "FILTER", "ROLLBACK", "REPORT", "EXIT", "QUIT"
    };
    return std::find(commands.begin(), commands.end(), command) != commands.end();
}

const char *errorName(Status code) {
    switch (code) {
        case Status::BadArg: return "ARGS";
        case Status::Syntax: return "SYNTAX";
        case Status::Field: return "FIELD";
        case Status::Tier: return "TIER";
        case Status::Range: return "RANGE";
        case Status::BadState: return "STATUS";
        case Status::Duplicate: return "DUP";
        case Status::NotFound: return "NOTFOUND";
        case Status::State: return "STATE";
        case Status::Limit: return "LIMIT";
        case Status::Noop: return "NOOP";
        case Status::Empty: return "EMPTY";
        case Status::Command: return "CMD";
        default: return "";
    }
}
}  // namespace engine
