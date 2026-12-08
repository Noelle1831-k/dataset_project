#include "common.hpp"

namespace engine {

namespace {

bool isIdStart(char ch) {
    return ch >= 'a' && ch <= 'z';
}

bool isIdBody(char ch) {
    return isIdStart(ch) || (ch >= '0' && ch <= '9') || ch == '_';
}

bool isKeyBody(char ch) {
    return isIdBody(ch);
}

std::string trim(const std::string &line) {
    size_t begin = 0;
    while (begin < line.size() &&
           (line[begin] == ' ' || line[begin] == '\t' || line[begin] == '\r')) {
        ++begin;
    }
    size_t end = line.size();
    while (end > begin &&
           (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r')) {
        --end;
    }
    return line.substr(begin, end - begin);
}

}  // namespace

ParsedLine parseLine(const std::string &line) {
    ParsedLine parsed;
    std::string body = trim(line);
    if (body.empty()) {
        parsed.blank = true;
        return parsed;
    }
    std::vector<std::string> parts;
    size_t cursor = 0;
    while (cursor < body.size()) {
        while (cursor < body.size() && (body[cursor] == ' ' || body[cursor] == '\t')) {
            ++cursor;
        }
        if (cursor >= body.size()) {
            break;
        }
        size_t end = cursor;
        while (end < body.size() && body[end] != ' ' && body[end] != '\t') {
            ++end;
        }
        parts.push_back(body.substr(cursor, end - cursor));
        cursor = end;
    }
    if (parts.empty()) {
        parsed.blank = true;
        return parsed;
    }
    const std::string &rawCommand = parts[0];
    for (char ch : rawCommand) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
            throw ProtocolError("SYNTAX");
        }
    }
    parsed.command = rawCommand;
    std::transform(parsed.command.begin(), parsed.command.end(),
                   parsed.command.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    for (size_t index = 1; index < parts.size(); ++index) {
        const std::string &token = parts[index];
        size_t equals = token.find('=');
        if (equals == std::string::npos || token.find('=', equals + 1) != std::string::npos) {
            throw ProtocolError("SYNTAX");
        }
        std::string key = token.substr(0, equals);
        std::string value = token.substr(equals + 1);
        if (key.empty() || value.empty() || !isIdStart(key[0])) {
            throw ProtocolError("SYNTAX");
        }
        for (char ch : key) {
            if (!isKeyBody(ch)) {
                throw ProtocolError("SYNTAX");
            }
        }
        if (parsed.args.find(key) != parsed.args.end()) {
            throw ProtocolError("SYNTAX");
        }
        parsed.args[key] = value;
    }
    return parsed;
}

i64 parseInt(const std::string &text) {
    size_t index = 0;
    if (index < text.size() && text[index] == '-') {
        ++index;
    }
    size_t digits = text.size() - index;
    if (digits < 1 || digits > 9) {
        throw ProtocolError("SYNTAX");
    }
    for (size_t pos = index; pos < text.size(); ++pos) {
        if (text[pos] < '0' || text[pos] > '9') {
            throw ProtocolError("SYNTAX");
        }
    }
    i64 value = std::stoll(text);
    if (value < -999999999LL || value > 999999999LL) {
        throw ProtocolError("RANGE");
    }
    return value;
}

std::string parseId(const std::string &text) {
    if (text.empty() || text.size() > 16 || !isIdStart(text[0])) {
        throw ProtocolError("SYNTAX");
    }
    for (char ch : text) {
        if (!isIdBody(ch)) {
            throw ProtocolError("SYNTAX");
        }
    }
    return text;
}

void requireKeys(const Args &args,
                 std::initializer_list<std::string> required,
                 std::initializer_list<std::string> optional) {
    for (const auto &entry : args) {
        bool allowed = false;
        for (const auto &key : required) {
            if (entry.first == key) {
                allowed = true;
                break;
            }
        }
        for (const auto &key : optional) {
            if (entry.first == key) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            throw ProtocolError("SYNTAX");
        }
    }
    for (const auto &key : required) {
        if (args.find(key) == args.end()) {
            throw ProtocolError("SYNTAX");
        }
    }
}

}  // namespace engine
