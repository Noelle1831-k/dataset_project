#include "common.hpp"

using namespace std;
using namespace engine;

Tokenized engine::split_line(const string &line) {
    Tokenized result;
    string text = line;
    if (!text.empty() && text.back() == '\r') {
        text.pop_back();
    }
    if (text.size() > 512) {
        return result;
    }
    istringstream stream(text);
    string token;
    while (stream >> token) {
        result.tokens.push_back(token);
        if (result.tokens.size() > 64) {
            return result;
        }
    }
    result.ok = true;
    return result;
}

bool engine::parse_int(const string &token, i64 &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = token[0] == '-';
    if (negative) {
        index = 1;
        if (index == token.size()) {
            return false;
        }
    }
    i64 value = 0;
    for (; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (value > (922337203685477580LL - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    out = negative ? -value : value;
    return true;
}

bool engine::in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

KeyValue engine::parse_key_value(const string &token) {
    KeyValue result;
    size_t equal = token.find('=');
    if (equal == string::npos || token.find('=', equal + 1) != string::npos) {
        return result;
    }
    if (equal == 0 || equal + 1 == token.size()) {
        return result;
    }
    result.key = token.substr(0, equal);
    result.value = token.substr(equal + 1);
    for (char &ch : result.key) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    result.ok = true;
    return result;
}

bool engine::valid_identifier(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool engine::valid_title(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (char ch : token) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Exists: return "EXISTS";
        case Status::Limit: return "LIMIT";
        default: return "";
    }
}
