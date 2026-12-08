#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

bool is_integer(const string &value) {
    if (value.empty()) return false;
    size_t start = (value[0] == '-') ? 1 : 0;
    if (start == value.size()) return false;
    for (size_t index = start; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) return false;
    }
    return true;
}

bool identifier_ok(const string &value) {
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    return true;
}

} // namespace

Parsed lex_tokenize(const string &line) {
    size_t begin = 0;
    while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) ++begin;
    size_t end = line.size();
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) --end;
    string text = line.substr(begin, end - begin);
    if (text.empty() || text[0] == '#') return Parsed{"", {}};
    if (text.size() > 4096) throw LexFailure{Status::Syntax};
    vector<string> parts;
    istringstream stream(text);
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.size() > 24) throw LexFailure{Status::Syntax};
    string command = parts[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (char ch : command) {
        if (!isupper(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch))
            && ch != '_') throw LexFailure{Status::Syntax};
    }
    Args args;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        size_t equals = part.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == part.size()
            || part.find('=', equals + 1) != string::npos) throw LexFailure{Status::Syntax};
        string key = part.substr(0, equals);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key.empty() || !islower(static_cast<unsigned char>(key[0]))) {
            throw LexFailure{Status::Syntax};
        }
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch))
                && ch != '_') throw LexFailure{Status::Syntax};
        }
        if (args.count(key)) throw LexFailure{Status::Syntax};
        args[key] = part.substr(equals + 1);
    }
    return Parsed{command, args};
}

void lex_require(const Args &args, initializer_list<const char *> required,
                 initializer_list<const char *> optional) {
    for (const auto &entry : args) {
        bool allowed = false;
        for (const char *key : required) allowed = allowed || entry.first == key;
        for (const char *key : optional) allowed = allowed || entry.first == key;
        if (!allowed) throw LexFailure{Status::BadArg};
    }
    for (const char *key : required) {
        if (!args.count(key)) throw LexFailure{Status::BadArg};
    }
}

i64 lex_int(const string &value, i64 low, i64 high) {
    if (!is_integer(value)) throw LexFailure{Status::BadArg};
    i64 number = 0;
    bool negative = value[0] == '-';
    for (size_t index = negative ? 1 : 0; index < value.size(); ++index) {
        int digit = value[index] - '0';
        if (number > (numeric_limits<i64>::max() - digit) / 10) throw LexFailure{Status::BadArg};
        number = number * 10 + digit;
    }
    if (negative) number = -number;
    if (number < low || number > high) throw LexFailure{Status::BadArg};
    return number;
}

string lex_enum(const string &value, initializer_list<const char *> choices) {
    string token = value;
    for (char &ch : token) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (const char *choice : choices) {
        if (token == choice) return token;
    }
    throw LexFailure{Status::BadArg};
}

string lex_identifier(const string &value, size_t maxLen) {
    if (value.empty() || value.size() > maxLen || !identifier_ok(value)) {
        throw LexFailure{Status::BadArg};
    }
    return value;
}

} // namespace engine
