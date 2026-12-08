#include "common.hpp"

namespace engine {

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

map<string, string> parse_pairs(const vector<string> &tokens) {
    map<string, string> pairs;
    for (size_t index = 1; index < tokens.size(); index += 1) {
        const string &token = tokens[index];
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size() ||
            token.find('=', equals + 1) != string::npos) {
            throw Error{Status::Syntax};
        }
        string key = token.substr(0, equals);
        if (pairs.count(key) != 0) {
            throw Error{Status::Syntax};
        }
        pairs[key] = token.substr(equals + 1);
    }
    return pairs;
}

i64 parse_int(const string &raw) {
    if (raw.empty()) {
        throw Error{Status::BadValue};
    }
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start >= raw.size()) {
        throw Error{Status::BadValue};
    }
    for (size_t index = start; index < raw.size(); index += 1) {
        if (!std::isdigit(static_cast<unsigned char>(raw[index]))) {
            throw Error{Status::BadValue};
        }
    }
    try {
        i64 value = std::stoll(raw);
        if (value < -1000000000LL || value > 1000000000LL) {
            throw Error{Status::BadValue};
        }
        return value;
    } catch (const std::exception &) {
        throw Error{Status::BadValue};
    }
}

i64 bounded_int(const string &raw, i64 low, i64 high) {
    i64 value = parse_int(raw);
    if (value < low || value > high) {
        throw Error{Status::BadValue};
    }
    return value;
}

void require_keys(const map<string, string> &pairs, const vector<string> &allowed,
                  const vector<string> &required) {
    for (const auto &entry : pairs) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw Error{Status::BadArg};
        }
    }
    for (const auto &key : required) {
        if (pairs.count(key) == 0) {
            throw Error{Status::BadArg};
        }
    }
}

string to_upper(string text) {
    for (char &value : text) {
        value = static_cast<char>(std::toupper(static_cast<unsigned char>(value)));
    }
    return text;
}

const char *status_code(Status status) {
    switch (status) {
    case Status::BadArg: return "BAD_ARG";
    case Status::BadValue: return "BAD_VALUE";
    case Status::Syntax: return "SYNTAX";
    case Status::Exists: return "EXISTS";
    case Status::NotFound: return "NOT_FOUND";
    case Status::NoRev: return "NO_REV";
    case Status::UnknownCmd: return "UNKNOWN_CMD";
    default: return "OK";
    }
}

} // namespace engine
