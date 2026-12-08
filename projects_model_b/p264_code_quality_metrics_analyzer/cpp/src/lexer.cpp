#include "common.hpp"

namespace engine {
ParsedLine lexLine(const std::string& raw) {
    ParsedLine line;
    std::size_t begin = 0;
    std::size_t end = raw.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(raw[begin]))) ++begin;
    while (end > begin && std::isspace(static_cast<unsigned char>(raw[end - 1]))) --end;
    if (begin == end) return line;

    std::vector<std::string> tokens;
    std::size_t cursor = begin;
    while (cursor < end) {
        while (cursor < end && std::isspace(static_cast<unsigned char>(raw[cursor]))) ++cursor;
        std::size_t start = cursor;
        while (cursor < end && !std::isspace(static_cast<unsigned char>(raw[cursor]))) ++cursor;
        if (start < cursor) tokens.push_back(raw.substr(start, cursor - start));
    }
    line.command = tokens.front();
    for (char& ch : line.command) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    for (std::size_t index = 1; index < tokens.size(); ++index) {
        const std::string& token = tokens[index];
        std::size_t first = token.find('=');
        if (first == std::string::npos || first == 0 || first + 1 == token.size() ||
            token.rfind('=') != first) {
            line.error = true;
            continue;
        }
        std::string key = token.substr(0, first);
        if (line.args.count(key) != 0U) {
            line.error = true;
            continue;
        }
        line.args[key] = token.substr(first + 1);
    }
    return line;
}

bool parseInteger(const std::string& text, i64& value) {
    if (text.empty()) return false;
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index == text.size()) return false;
    i64 parsed = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') return false;
        int digit = ch - '0';
        if (parsed > (std::numeric_limits<i64>::max() - digit) / 10) return false;
        parsed = parsed * 10 + digit;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool validId(const std::string& value) {
    if (value.empty() || value.size() > 16) return false;
    for (char ch : value) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') return false;
    }
    return true;
}

bool exactKeys(const ParsedLine& line, std::initializer_list<std::string> keys) {
    if (line.error || line.args.size() != keys.size()) return false;
    for (const std::string& key : keys) {
        if (line.args.count(key) == 0U) return false;
    }
    return true;
}
} // namespace engine
