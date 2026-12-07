#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static bool nameChar(char ch) {
    unsigned char value = static_cast<unsigned char>(ch);
    return std::isupper(value) != 0 || std::isdigit(value) != 0 || ch == '_';
}

static bool idChar(char ch) {
    unsigned char value = static_cast<unsigned char>(ch);
    return std::isalnum(value) != 0 || ch == '_' || ch == '-';
}

Status parseLine(const std::string &line, ParsedLine &parsed, bool &blank) {
    // Split a trimmed protocol line into a command and unique key/value pairs.
    parsed = ParsedLine{};
    const size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        blank = true;
        return Status::Ok;
    }
    const size_t last = line.find_last_not_of(" \t\r\n");
    std::istringstream stream(line.substr(first, last - first + 1));
    std::vector<std::string> words;
    std::string word;
    while (stream >> word) {
        words.push_back(word);
    }
    for (char ch : words[0]) {
        if (!nameChar(ch)) {
            return Status::Syntax;
        }
    }
    parsed.command = words[0];
    for (size_t index = 1; index < words.size(); ++index) {
        const std::string &token = words[index];
        const size_t marker = token.find('=');
        if (marker == std::string::npos || marker == 0 ||
            token.find('=', marker + 1) != std::string::npos) {
            return Status::Syntax;
        }
        const std::string key = token.substr(0, marker);
        const std::string value = token.substr(marker + 1);
        if (key.empty() || value.empty()) {
            return Status::Syntax;
        }
        for (char ch : key) {
            unsigned char code = static_cast<unsigned char>(ch);
            if (std::isalnum(code) == 0 && ch != '_') {
                return Status::Syntax;
            }
        }
        if (parsed.args.count(key) != 0) {
            return Status::Syntax;
        }
        parsed.args.emplace(key, value);
    }
    blank = false;
    return Status::Ok;
}

i64 decodeInt(const std::string &text, Status &status) {
    // Strict decimal parse bounded to one billion for exact cross-language parity.
    status = Status::BadArg;
    if (text.empty()) {
        return 0;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == text.size()) {
        return 0;
    }
    constexpr i64 limit = 1000000000;
    i64 value = 0;
    for (; index < text.size(); ++index) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
        if (value > limit) {
            return 0;
        }
    }
    if (negative) {
        value = -value;
    }
    status = Status::Ok;
    return value;
}

std::string decodeId(const std::string &text, std::size_t maximum, Status &status) {
    // Entity identifiers are short ASCII words with dash/underscore support.
    status = Status::BadArg;
    if (text.empty() || text.size() > maximum) {
        return "";
    }
    for (char ch : text) {
        if (!idChar(ch)) {
            return "";
        }
    }
    status = Status::Ok;
    return text;
}

Status requireKeys(const ParsedLine &parsed, const std::vector<std::string> &required,
                   const std::vector<std::string> &optional) {
    // Unknown and missing keys are syntax failures; values decode separately.
    for (const std::string &key : required) {
        if (parsed.args.count(key) == 0) {
            return Status::Syntax;
        }
    }
    for (const auto &entry : parsed.args) {
        bool allowed = std::find(required.begin(), required.end(), entry.first) != required.end();
        if (!allowed) {
            allowed = std::find(optional.begin(), optional.end(), entry.first) != optional.end();
        }
        if (!allowed) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

const char *statusCode(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Exists: return "EXISTS";
    case Status::Conflict: return "CONFLICT";
    case Status::Range: return "RANGE";
    case Status::State: return "STATE";
    case Status::Unknown: return "UNKNOWN";
    case Status::Limit: return "LIMIT";
    default: return "STATE";
    }
}

} // namespace engine
