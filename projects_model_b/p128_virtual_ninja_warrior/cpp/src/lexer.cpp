#include "common.hpp"

#include <limits>
#include <sstream>

using namespace std;

namespace engine {

namespace {

bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           is_ascii_digit(ch);
}

char ascii_upper(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return static_cast<char>(ch - 'a' + 'A');
    }
    return ch;
}

}  // namespace

vector<string> tokenize(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 parse_int(const string& token, i64 low, i64 high) {
    if (token.empty()) {
        throw ProtocolError{"NUMBER"};
    }
    bool negative = token[0] == '-';
    size_t offset = negative ? 1 : 0;
    if (offset == token.size()) {
        throw ProtocolError{"NUMBER"};
    }
    for (size_t index = offset; index < token.size(); ++index) {
        if (!is_ascii_digit(token[index])) {
            throw ProtocolError{"NUMBER"};
        }
    }
    i64 value = 0;
    const i64 maximum = numeric_limits<i64>::max();
    for (size_t index = offset; index < token.size(); ++index) {
        i64 digit = static_cast<i64>(token[index] - '0');
        if (value > (maximum - digit) / 10) {
            throw ProtocolError{"RANGE"};
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ProtocolError{"RANGE"};
    }
    return value;
}

string parse_ident(const string& token, size_t maximum) {
    if (token.empty() || token.size() > maximum) {
        throw ProtocolError{"ID"};
    }
    for (char ch : token) {
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            throw ProtocolError{maximum > 16 ? "NAME" : "ID"};
        }
    }
    return token;
}

FilterMode parse_status(const string& token) {
    string value;
    value.reserve(token.size());
    for (char ch : token) {
        value.push_back(ascii_upper(ch));
    }
    if (value == "ANY") {
        return FilterMode::ANY;
    }
    if (value == "ACTIVE") {
        return FilterMode::ACTIVE;
    }
    if (value == "DOWN") {
        return FilterMode::DOWN;
    }
    throw ProtocolError{"STATUS"};
}

}  // namespace engine
