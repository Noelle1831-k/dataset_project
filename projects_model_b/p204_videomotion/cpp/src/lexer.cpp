#include "common.hpp"

#include <cctype>

using namespace std;

namespace engine {

static string toUpper(const string& text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(toupper(static_cast<unsigned char>(out[i])));
    }
    return out;
}

static string toLower(const string& text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(tolower(static_cast<unsigned char>(out[i])));
    }
    return out;
}

static vector<string> splitWs(const string& line) {
    vector<string> parts;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        bool blank = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
        if (blank) {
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

Command parseLine(const string& line) {
    Command command;
    vector<string> parts = splitWs(line);
    if (parts.empty()) {
        return command;
    }
    command.present = true;
    if (parts[0].size() > kMaxTokenLen) {
        throw ParseError("SYNTAX");
    }
    command.verb = toUpper(parts[0]);
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& part = parts[i];
        size_t first = part.find('=');
        if (first == string::npos || part.find('=', first + 1) != string::npos) {
            throw ParseError("SYNTAX");
        }
        string key = part.substr(0, first);
        string value = part.substr(first + 1);
        if (key.empty() || value.empty() || key.size() > kMaxTokenLen) {
            throw ParseError("SYNTAX");
        }
        command.tokens.emplace_back(toLower(key), value);
    }
    return command;
}

i64 parseIntStrict(const string& text, i64 lo, i64 hi) {
    size_t start = 0;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        start = 1;
    }
    if (start >= text.size() || text.size() - start > kMaxIntDigits) {
        throw ParseError("ARG", text);
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            throw ParseError("ARG", text);
        }
    }
    i64 value = static_cast<i64>(strtoll(text.c_str(), nullptr, 10));
    if (value < lo || value > hi) {
        throw ParseError("RANGE", text);
    }
    return value;
}

std::string parseId(const std::string& text) {
    if (text.empty() || text.size() > 32) {
        throw ParseError("ARG", text);
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            throw ParseError("ARG", text);
        }
    }
    return text;
}

std::map<std::string, std::string> decodeArgs(const Tokens& tokens,
                                              const std::vector<std::string>& required,
                                              const std::vector<std::string>& optional) {
    map<string, string> allowed;
    for (size_t i = 0; i < required.size(); ++i) {
        allowed[required[i]] = required[i];
    }
    for (size_t i = 0; i < optional.size(); ++i) {
        allowed[optional[i]] = optional[i];
    }
    map<string, string> args;
    for (size_t i = 0; i < tokens.size(); ++i) {
        const pair<string, string>& token = tokens[i];
        if (allowed.find(token.first) == allowed.end()) {
            throw ParseError("ARG", token.first);
        }
        if (args.find(token.first) != args.end()) {
            throw ParseError("SYNTAX");
        }
        args[token.first] = token.second;
    }
    for (size_t i = 0; i < required.size(); ++i) {
        if (args.find(required[i]) == args.end()) {
            throw ParseError("ARG", required[i]);
        }
    }
    return args;
}

}  // namespace engine
