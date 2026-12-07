#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool ascii_word(char ch) {
    return ascii_alpha(ch) || ascii_digit(ch) || ch == '_' || ch == '-' || ch == '.';
}

bool key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || ascii_digit(ch) || ch == '_';
}

}  // namespace

string engine::status_text(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOTFOUND";
        case Status::Locked: return "LOCKED";
        case Status::Transition: return "TRANSITION";
        case Status::Empty: return "EMPTY";
    }
    return "SYNTAX";
}

string engine::valid_name(const string &value, size_t maximum) {
    if (value.empty() || value.size() > maximum || !ascii_alpha(value[0])) {
        if (value.empty() || value.size() > maximum ||
            !(ascii_alpha(value[0]) || ascii_digit(value[0]))) {
            throw ProtocolError(Status::BadArg, "bad-name");
        }
    }
    for (size_t index = 1; index < value.size(); ++index) {
        if (!ascii_word(value[index])) {
            throw ProtocolError(Status::BadArg, "bad-name");
        }
    }
    if (value.size() == 1 && !ascii_word(value[0])) {
        throw ProtocolError(Status::BadArg, "bad-name");
    }
    return value;
}

i64 engine::parse_int(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw ProtocolError(Status::BadArg, "not-integer");
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
        if (text.size() == 1) {
            throw ProtocolError(Status::BadArg, "not-integer");
        }
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        if (!ascii_digit(text[index])) {
            throw ProtocolError(Status::BadArg, "not-integer");
        }
        if (value > (numeric_limits<i64>::max() - 9) / 10) {
            throw ProtocolError(Status::Range, "integer-range");
        }
        value = value * 10 + (text[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ProtocolError(Status::Range, "integer-range");
    }
    return value;
}

i64 engine::parse_date(const string &text) {
    if (text.size() != 8) {
        throw ProtocolError(Status::BadArg, "date-format");
    }
    for (char ch : text) {
        if (!ascii_digit(ch)) {
            throw ProtocolError(Status::BadArg, "date-format");
        }
    }
    i64 year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 +
               (text[2] - '0') * 10 + (text[3] - '0');
    i64 month = (text[4] - '0') * 10 + (text[5] - '0');
    i64 day = (text[6] - '0') * 10 + (text[7] - '0');
    if (year < 2000 || year > 2099) {
        throw ProtocolError(Status::Range, "date-range");
    }
    i64 days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        days[1] = 29;
    }
    if (month < 1 || month > 12 || day < 1 || day > days[month - 1]) {
        throw ProtocolError(Status::Range, "date-calendar");
    }
    return year * 10000 + month * 100 + day;
}

Decoded engine::decode_command(const string &line) {
    if (line.size() > 4096) {
        throw ProtocolError(Status::Syntax, "line-too-long");
    }
    istringstream stream(line);
    string token;
    vector<string> tokens;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        throw ProtocolError(Status::Syntax, "empty-command");
    }
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (command.empty()) {
        throw ProtocolError(Status::Syntax, "bad-command");
    }
    for (char ch : command) {
        if (!ascii_alpha(ch) || !(ch >= 'A' && ch <= 'Z')) {
            throw ProtocolError(Status::Syntax, "bad-command");
        }
    }
    Args args;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &part = tokens[index];
        size_t equals = part.find('=');
        if (equals == string::npos || part.find('=', equals + 1) != string::npos ||
            equals == 0 || equals + 1 == part.size()) {
            throw ProtocolError(Status::Syntax, "bad-argument");
        }
        string key = part.substr(0, equals);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (!((key[0] >= 'a' && key[0] <= 'z') || ascii_digit(key[0]))) {
            throw ProtocolError(Status::Syntax, "bad-key-value");
        }
        for (char ch : key) {
            if (!key_char(ch)) {
                throw ProtocolError(Status::Syntax, "bad-key-value");
            }
        }
        if (has_arg(args, key)) {
            throw ProtocolError(Status::Syntax, "duplicate-key");
        }
        args.push_back(make_pair(key, part.substr(equals + 1)));
    }
    return Decoded{command, args};
}

const string *engine::find_arg(const Args &args, const string &key) {
    for (const auto &entry : args) {
        if (entry.first == key) {
            return &entry.second;
        }
    }
    return nullptr;
}

bool engine::has_arg(const Args &args, const string &key) {
    return find_arg(args, key) != nullptr;
}
