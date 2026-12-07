#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Status engine::parse_int(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) return Status::BadArg;
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == text.size()) return Status::BadArg;
    i64 parsed = 0;
    for (; index < text.size(); ++index) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') return Status::BadArg;
        const i64 digit = ch - '0';
        if (parsed > (numeric_limits<i64>::max() - digit) / 10) return Status::Range;
        parsed = parsed * 10 + digit;
    }
    if (negative) parsed = -parsed;
    if (parsed < low || parsed > high) return Status::Range;
    value = parsed;
    return Status::Ok;
}

Status engine::parse_pairs(const vector<string> &tokens,
                           const set<string> &allowed,
                           map<string, string> &pairs) {
    for (const string &token : tokens) {
        const size_t equals = token.find('=');
        if (equals == string::npos) return Status::Syntax;
        string key = token.substr(0, equals);
        const string value = token.substr(equals + 1);
        if (key.empty() || value.empty()) return Status::BadArg;
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (allowed.count(key) == 0 || pairs.count(key) != 0) return Status::BadArg;
        pairs[key] = value;
    }
    return Status::Ok;
}

Status engine::parse_category(const string &text, string &category) {
    string value = text;
    for (char &ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    static const set<string> choices = {"politics", "sports", "entertainment",
                                        "technology", "health", "business"};
    if (choices.count(value) == 0) return Status::BadArg;
    category = value;
    return Status::Ok;
}

string engine::error_line(Status status) {
    if (status == Status::Syntax) return "ERR SYNTAX";
    if (status == Status::BadArg) return "ERR ARG";
    if (status == Status::Range) return "ERR RANGE";
    if (status == Status::Duplicate) return "ERR DUP";
    if (status == Status::Full) return "ERR FULL";
    if (status == Status::NotFound) return "ERR NOT_FOUND";
    if (status == Status::Empty) return "ERR EMPTY";
    return "ERR SYNTAX";
}
