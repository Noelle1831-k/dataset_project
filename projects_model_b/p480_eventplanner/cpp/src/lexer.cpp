#include "common.hpp"

#include <algorithm>
#include <utility>

namespace engine {
namespace {

bool isAsciiSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\v' || ch == '\f';
}

bool listed(const std::vector<std::string>& keys, const std::string& key) {
    return std::find(keys.begin(), keys.end(), key) != keys.end();
}

}  // namespace

std::string statusCode(Status status) {
    switch (status) {
        case Status::Ok:
            return "OK";
        case Status::Arg:
            return "ERR ARG";
        case Status::Type:
            return "ERR TYPE";
        case Status::Range:
            return "ERR RANGE";
        case Status::Dup:
            return "ERR DUP";
        case Status::Capacity:
            return "ERR CAPACITY";
        case Status::Budget:
            return "ERR BUDGET";
        case Status::Empty:
            return "ERR EMPTY";
        case Status::Cmd:
            return "ERR CMD";
        case Status::NotFound:
            return "ERR NOTFOUND";
    }
    return "ERR CMD";
}

std::vector<std::string> splitTokens(const std::string& line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isAsciiSpace(line[index])) {
            ++index;
        }
        const std::size_t start = index;
        while (index < line.size() && !isAsciiSpace(line[index])) {
            ++index;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool isAsciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isAsciiAlphaNumeric(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

Status parseKeyValues(const std::vector<std::string>& tokens, Values& values) {
    values.clear();
    for (const std::string& token : tokens) {
        const std::size_t equals = token.find('=');
        if (equals == std::string::npos) {
            return Status::Arg;
        }
        const std::string key = token.substr(0, equals);
        const std::string raw = token.substr(equals + 1);
        if (key.empty() || raw.empty() || values.find(key) != values.end()) {
            return Status::Arg;
        }
        values.emplace(key, raw);
    }
    return Status::Ok;
}

Status checkKeys(const Values& values,
                 const std::vector<std::string>& required,
                 const std::vector<std::string>& optional) {
    for (const auto& entry : values) {
        if (!listed(required, entry.first) && !listed(optional, entry.first)) {
            return Status::Arg;
        }
    }
    for (const std::string& key : required) {
        if (values.find(key) == values.end()) {
            return Status::Arg;
        }
    }
    return Status::Ok;
}

Status decodeInt(const std::string& text, i64 low, i64 high, i64& out) {
    if (text.empty() || text.size() > 9) {
        return Status::Type;
    }
    for (char ch : text) {
        if (!isAsciiDigit(ch)) {
            return Status::Type;
        }
    }
    i64 value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) {
        return Status::Range;
    }
    out = value;
    return Status::Ok;
}

Status decodeId(const std::string& text, std::string& out) {
    if (text.empty() || text.size() > 15) {
        return Status::Arg;
    }
    for (char ch : text) {
        if (!isAsciiAlphaNumeric(ch)) {
            return Status::Arg;
        }
    }
    out = text;
    return Status::Ok;
}

Status decodeCats(const std::string& text,
                  const std::array<std::string, 4>& vocabulary,
                  std::vector<std::string>& out) {
    out.clear();
    if (text == "none") {
        return Status::Ok;
    }
    std::size_t start = 0;
    while (true) {
        const std::size_t comma = text.find(',', start);
        const std::string part = text.substr(
            start, comma == std::string::npos ? std::string::npos : comma - start);
        if (std::find(vocabulary.begin(), vocabulary.end(), part) ==
            vocabulary.end()) {
            return Status::Arg;
        }
        if (std::find(out.begin(), out.end(), part) != out.end()) {
            return Status::Arg;
        }
        out.push_back(part);
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (out.empty() || out.size() > vocabulary.size()) {
        return Status::Arg;
    }
    return Status::Ok;
}

}  // namespace engine
