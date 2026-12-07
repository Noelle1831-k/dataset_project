#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

char ascii_lower(char value) {
    if (value >= 'A' && value <= 'Z') {
        return static_cast<char>(value - 'A' + 'a');
    }
    return value;
}

bool valid_id_character(char value) {
    return (value >= 'A' && value <= 'Z') ||
           (value >= 'a' && value <= 'z') ||
           (value >= '0' && value <= '9') ||
           value == '_' || value == '-';
}

}  // namespace

namespace engine {

void fail(Status status) {
    throw ProtocolError{status};
}

std::string status_code(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Range: return "RANGE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN";
    }
    return "UNKNOWN";
}

Command tokenize(const std::string& line) {
    istringstream input(line);
    vector<string> parts;
    string token;
    while (input >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        fail(Status::Syntax);
    }
    Command command;
    command.verb = parts.front();
    for (char& value : command.verb) {
        value = static_cast<char>(toupper(static_cast<unsigned char>(value)));
    }
    command.args.assign(parts.begin() + 1, parts.end());
    return command;
}

std::string decode_id(const std::string& raw) {
    if (raw.empty() || raw.size() > 24) {
        fail(Status::BadArg);
    }
    for (char value : raw) {
        if (!valid_id_character(value)) {
            fail(Status::BadArg);
        }
    }
    return raw;
}

i64 decode_uint(const std::string& raw, i64 low, i64 high) {
    if (raw.empty()) {
        fail(Status::BadArg);
    }
    i64 value = 0;
    for (char item : raw) {
        if (item < '0' || item > '9') {
            fail(Status::BadArg);
        }
        const i64 digit = static_cast<i64>(item - '0');
        if (value > (high - digit) / 10) {
            fail(Status::Range);
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        fail(Status::Range);
    }
    return value;
}

std::vector<std::pair<std::string, std::string>> decode_key_values(
    const std::vector<std::string>& tokens,
    const std::unordered_set<std::string>& allowed) {
    if (tokens.empty()) {
        fail(Status::BadArg);
    }
    vector<pair<string, string>> decoded;
    for (const string& token : tokens) {
        if (static_cast<size_t>(count(token.begin(), token.end(), '=')) != 1) {
            fail(Status::Syntax);
        }
        const size_t split = token.find('=');
        string key = token.substr(0, split);
        const string raw = token.substr(split + 1);
        for (char& value : key) {
            value = ascii_lower(value);
        }
        bool duplicate = false;
        for (const auto& existing : decoded) {
            if (existing.first == key) {
                duplicate = true;
                break;
            }
        }
        if (allowed.find(key) == allowed.end() || duplicate || raw.empty()) {
            fail(Status::BadArg);
        }
        decoded.emplace_back(key, raw);
    }
    return decoded;
}

Filters decode_filters(const std::vector<std::string>& tokens) {
    static const unordered_set<string> allowed = {
        "difficulty", "status", "min_pieces", "max_pieces"
    };
    const auto raw = tokens.empty()
        ? vector<pair<string, string>>{}
        : decode_key_values(tokens, allowed);
    optional<string> difficulty;
    optional<string> status;
    optional<string> min_pieces;
    optional<string> max_pieces;
    for (const auto& entry : raw) {
        if (entry.first == "difficulty") {
            difficulty = entry.second;
        } else if (entry.first == "status") {
            status = entry.second;
        } else if (entry.first == "min_pieces") {
            min_pieces = entry.second;
        } else if (entry.first == "max_pieces") {
            max_pieces = entry.second;
        }
    }
    Filters result;
    if (difficulty) {
        result.difficulty = decode_uint(*difficulty, 1, 5);
    }
    if (status) {
        string normalized = *status;
        for (char& value : normalized) {
            value = ascii_lower(value);
        }
        if (normalized == "active") {
            result.completed = false;
        } else if (normalized == "complete") {
            result.completed = true;
        } else {
            fail(Status::BadArg);
        }
    }
    if (min_pieces) {
        result.min_pieces = decode_uint(*min_pieces, 4, 1000);
    }
    if (max_pieces) {
        result.max_pieces = decode_uint(*max_pieces, 4, 1000);
    }
    if (result.min_pieces.value_or(0) > result.max_pieces.value_or(1000)) {
        fail(Status::Range);
    }
    return result;
}

}  // namespace engine
