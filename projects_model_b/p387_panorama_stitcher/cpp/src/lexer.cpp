#include "common.hpp"

namespace engine {

namespace {

bool isAlphaChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

} // namespace

std::string toLower(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch + ('a' - 'A'));
        }
    }
    return result;
}

std::string statusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Exists: return "EXISTS";
        case Status::Range: return "RANGE";
        case Status::Limit: return "LIMIT";
        case Status::Syntax: return "SYNTAX";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::Unknown: return "UNKNOWN";
        default: return "";
    }
}

std::vector<std::string> splitTokens(const std::string& line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

std::vector<std::string> splitList(const std::string& text) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : text) {
        if (ch == ',') {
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
    return parts;
}

bool validKey(const std::string& key) {
    if (key.empty() || key.size() > 16 || !isAlphaChar(key[0])) {
        return false;
    }
    for (std::size_t i = 1; i < key.size(); ++i) {
        char ch = key[i];
        if (!isAlphaChar(ch) && !isDigitChar(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validTag(const std::string& tag) {
    if (tag.empty() || tag.size() > 16 || !(isAlphaChar(tag[0]) || isDigitChar(tag[0]))) {
        return false;
    }
    for (std::size_t i = 1; i < tag.size(); ++i) {
        char ch = tag[i];
        if (!isAlphaChar(ch) && !isDigitChar(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

Status parseInteger(const std::string& text, i64& value) {
    if (text.empty()) {
        return Status::Syntax;
    }
    std::size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        ++pos;
    }
    if (pos >= text.size()) {
        return Status::Syntax;
    }
    const uint64_t limit = negative ? 9223372036854775808ULL : 9223372036854775807ULL;
    uint64_t magnitude = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (!isDigitChar(ch)) {
            return Status::Syntax;
        }
        uint64_t digit = static_cast<uint64_t>(ch - '0');
        if (magnitude > (limit - digit) / 10ULL) {
            return Status::Syntax;
        }
        magnitude = magnitude * 10ULL + digit;
    }
    if (negative && magnitude == 9223372036854775808ULL) {
        value = std::numeric_limits<i64>::min();
    } else {
        value = negative ? -static_cast<i64>(magnitude) : static_cast<i64>(magnitude);
    }
    return Status::Ok;
}

const Arg* findArg(const Args& args, const std::string& key) {
    for (const Arg& arg : args) {
        if (arg.key == key) {
            return &arg;
        }
    }
    return nullptr;
}

Status readInt(const Args& args, const std::string& key, bool required, i64 fallback, i64& value) {
    const Arg* arg = findArg(args, key);
    if (arg == nullptr) {
        value = fallback;
        return required ? Status::BadArg : Status::Ok;
    }
    return parseInteger(arg->value, value);
}

Parsed parseLine(const std::string& line) {
    Parsed parsed;
    std::vector<std::string> tokens = splitTokens(line);
    if (tokens.empty()) {
        parsed.error = Status::Syntax;
        return parsed;
    }
    std::string command = tokens[0];
    for (char& ch : command) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - ('a' - 'A'));
        }
    }
    if (command.empty() || command.size() > 16) {
        parsed.error = Status::Syntax;
        return parsed;
    }
    for (char ch : command) {
        if (!isAlphaChar(ch) && ch != '_') {
            parsed.error = Status::Syntax;
            return parsed;
        }
    }
    parsed.command = command;
    for (std::size_t i = 1; i < tokens.size(); ++i) {
        const std::string& token = tokens[i];
        if (std::count(token.begin(), token.end(), '=') != 1) {
            parsed.error = Status::Syntax;
            parsed.args.clear();
            return parsed;
        }
        std::size_t split = token.find('=');
        std::string key = toLower(token.substr(0, split));
        if (!validKey(key)) {
            parsed.error = Status::Syntax;
            parsed.args.clear();
            return parsed;
        }
        if (findArg(parsed.args, key) != nullptr) {
            parsed.error = Status::BadArg;
            parsed.args.clear();
            return parsed;
        }
        parsed.args.push_back(Arg{key, token.substr(split + 1)});
    }
    return parsed;
}

} // namespace engine
