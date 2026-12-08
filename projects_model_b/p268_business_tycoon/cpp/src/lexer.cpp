#include "common.hpp"

#include <cctype>

namespace engine {

bool split_line(const std::string &raw, std::string &command,
                std::vector<std::string> &tokens) {
    tokens.clear();
    std::istringstream stream(raw);
    std::string piece;
    if (!(stream >> piece)) {
        return false;
    }
    for (char &ch : piece) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    command = piece;
    while (stream >> piece) {
        tokens.push_back(piece);
    }
    return true;
}

void decode_fields(const std::vector<std::string> &tokens,
                   std::unordered_map<std::string, std::string> &fields) {
    fields.clear();
    for (const std::string &token : tokens) {
        std::size_t equals = token.find('=');
        if (equals == std::string::npos || equals == 0 ||
            equals + 1 == token.size()) {
            throw Failure(Status::BadArg);
        }
        std::string key = token.substr(0, equals);
        if (fields.count(key) != 0) {
            throw Failure(Status::BadArg);
        }
        fields[key] = token.substr(equals + 1);
    }
}

void require_fields(const std::unordered_map<std::string, std::string> &fields,
                    std::initializer_list<const char *> required,
                    std::initializer_list<const char *> optional) {
    for (const auto &entry : fields) {
        bool known = false;
        for (const char *key : required) {
            if (entry.first == key) {
                known = true;
            }
        }
        for (const char *key : optional) {
            if (entry.first == key) {
                known = true;
            }
        }
        if (!known) {
            throw Failure(Status::BadArg);
        }
    }
    for (const char *key : required) {
        if (fields.count(key) == 0) {
            throw Failure(Status::BadArg);
        }
    }
}

i64 parse_int(const std::string &text, i64 low, i64 high) {
    bool negative = !text.empty() && text[0] == '-';
    std::size_t start = negative ? 1 : 0;
    if (start == text.size()) {
        throw Failure(Status::Type);
    }
    i64 value = 0;
    for (std::size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw Failure(Status::Type);
        }
        if (value > 1000000000000LL) {
            throw Failure(Status::Range);
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Failure(Status::Range);
    }
    return value;
}

std::string parse_id(const std::string &text) {
    if (text.empty() || static_cast<i64>(text.size()) > MAX_ID_LEN) {
        throw Failure(Status::BadArg);
    }
    for (char ch : text) {
        bool allowed = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                       (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!allowed) {
            throw Failure(Status::BadArg);
        }
    }
    return text;
}

std::string parse_choice(const std::string &text,
                         std::initializer_list<const char *> choices) {
    std::string value;
    for (char ch : text) {
        value.push_back(static_cast<char>(
            std::toupper(static_cast<unsigned char>(ch))));
    }
    for (const char *candidate : choices) {
        if (value == candidate) {
            return value;
        }
    }
    throw Failure(Status::BadArg);
}

} // namespace engine
