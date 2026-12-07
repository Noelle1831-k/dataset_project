#include "app.hpp"
#include <cctype>
#include <sstream>

using namespace std;

bool split_line(const string &line, string &command, vector<string> &args) {
    args.clear();
    command.clear();
    istringstream reader(line);
    string token;
    if (!(reader >> token)) {
        return false;
    }
    for (char letter : token) {
        command.push_back(static_cast<char>(toupper(letter)));
    }
    while (reader >> token) {
        args.push_back(token);
    }
    return true;
}

bool parse_uint(const string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    long long value = 0;
    for (char digit : text) {
        if (digit < '0' || digit > '9') {
            return false;
        }
        value = value * 10 + (digit - '0');
        if (value > high) {
            return false;
        }
    }
    if (value < low) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_day(const string &text, int &out) {
    return parse_uint(text, 1, 31, out);
}

bool parse_amount(const string &text, int &out) {
    return parse_uint(text, 0, 999999999, out);
}

bool parse_kind(const string &text, string &out) {
    string upper;
    for (char letter : text) {
        upper.push_back(static_cast<char>(toupper(letter)));
    }
    if (upper == "INCOME" || upper == "EXPENSE") {
        out = upper;
        return true;
    }
    return false;
}

bool valid_token(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    if (!isalpha(static_cast<unsigned char>(text[0]))) {
        return false;
    }
    for (char letter : text) {
        if (!(isalnum(static_cast<unsigned char>(letter)) || letter == '_' || letter == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_id(const string &text) {
    return valid_token(text);
}

bool valid_category(const string &text) {
    return valid_token(text);
}
