#include "app.hpp"

#include <cctype>
#include <climits>
#include <sstream>

using namespace std;

namespace app {

ParseError::ParseError(const string &code) : code_(code) {}

const string &ParseError::code() const {
    return code_;
}

vector<string> tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int parse_int(const string &text, int low, int high) {
    if (text.empty()) {
        throw ParseError("BAD_INT");
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index == text.size()) {
        throw ParseError("BAD_INT");
    }
    long long value = 0;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw ParseError("BAD_INT");
        }
        value = value * 10 + (ch - '0');
        if (value > INT_MAX) {
            throw ParseError("RANGE");
        }
    }
    value *= sign;
    if (value < low || value > high) {
        throw ParseError("RANGE");
    }
    return static_cast<int>(value);
}

string parse_name(const string &text) {
    if (text.empty() || text.size() > 24) {
        throw ParseError("BAD_NAME");
    }
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            throw ParseError("BAD_NAME");
        }
    }
    return text;
}

vector<int> parse_values(const string &csv) {
    vector<string> parts;
    string part;
    istringstream stream(csv);
    while (getline(stream, part, ',')) {
        parts.push_back(part);
    }
    if (!csv.empty() && csv.back() == ',') {
        parts.push_back("");
    }
    if (parts.size() < 2 || parts.size() > static_cast<size_t>(MAX_VALUES)) {
        throw ParseError("BAD_VALUES");
    }
    vector<int> values;
    for (const string &item : parts) {
        if (item.empty()) {
            throw ParseError("BAD_VALUES");
        }
        try {
            values.push_back(parse_int(item, -1000000, 1000000));
        } catch (const ParseError &error) {
            if (error.code() == "RANGE") {
                throw ParseError("BAD_VALUES");
            }
            throw;
        }
    }
    return values;
}

}  // namespace app
