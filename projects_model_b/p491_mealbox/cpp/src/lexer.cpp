#include "common.hpp"

namespace engine {

vector<string> tokenize(const string& line) {
    if (line.size() > 256) {
        throw DomainError{Status::Syntax};
    }
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void expect_count(const vector<string>& tokens, size_t count) {
    if (tokens.size() != count) {
        throw DomainError{Status::Arg};
    }
}

string parse_code(const string& raw) {
    if (raw.empty() || raw.size() > 10) {
        throw DomainError{Status::Syntax};
    }
    for (char character : raw) {
        bool upper = character >= 'A' && character <= 'Z';
        bool digit = character >= '0' && character <= '9';
        if (!upper && !digit) {
            throw DomainError{Status::Syntax};
        }
    }
    return raw;
}

i64 parse_bounded_int(const string& raw, i64 low, i64 high) {
    if (raw.empty()) {
        throw DomainError{Status::Syntax};
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == raw.size()) {
        throw DomainError{Status::Syntax};
    }
    i64 value = 0;
    bool overflow = false;
    for (; index < raw.size(); ++index) {
        char character = raw[index];
        if (character < '0' || character > '9') {
            throw DomainError{Status::Syntax};
        }
        if (!overflow) {
            if (value > 100000000000000000LL) {
                overflow = true;
            } else {
                value = value * 10 + (character - '0');
            }
        }
    }
    if (overflow) {
        throw DomainError{Status::Range};
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw DomainError{Status::Range};
    }
    return value;
}

string parse_plan(const string& raw) {
    if (raw != "BASIC" && raw != "PLUS" && raw != "FAMILY") {
        throw DomainError{Status::Plan};
    }
    return raw;
}

i64 parse_qty(const string& raw) {
    return parse_bounded_int(raw, 1, 9);
}

}  // namespace engine
