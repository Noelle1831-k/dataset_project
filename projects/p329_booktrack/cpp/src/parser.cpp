#include "app.hpp"

using namespace std;

vector<string> split_line(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

long long parse_int(const string &token, long long low, long long high,
                    const string &code) {
    if (token.empty()) {
        throw ParseError(code);
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        throw ParseError(code);
    }
    for (size_t index = start; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            throw ParseError(code);
        }
    }
    long long value = 0;
    try {
        value = stoll(token);
    } catch (const exception &) {
        throw ParseError("ERR RANGE");
    }
    if (value < low || value > high) {
        throw ParseError("ERR RANGE");
    }
    return value;
}

string parse_word(const string &token, const string &code) {
    if (token.empty() || token.size() > 40) {
        throw ParseError(code);
    }
    for (char ch : token) {
        if (isspace(static_cast<unsigned char>(ch))) {
            throw ParseError(code);
        }
    }
    return token;
}

string parse_status(const string &token) {
    string value = token;
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (value != "all" && value != "unread" && value != "reading" &&
        value != "read") {
        throw ParseError("ERR ARG");
    }
    return value;
}

string parse_field(const string &token) {
    string value = token;
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (value != "TITLE" && value != "GENRE" && value != "TOTAL" &&
        value != "PRIORITY") {
        throw ParseError("ERR ARG");
    }
    return value;
}

void require_count(const vector<string> &tokens, size_t expected,
                   const string &code) {
    if (tokens.size() != expected) {
        throw ParseError(code);
    }
}
