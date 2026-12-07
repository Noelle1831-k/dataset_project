#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {
string upperCase(string text) {
    for (char& value : text) {
        value = static_cast<char>(toupper(value));
    }
    return text;
}

string lowerCase(string text) {
    for (char& value : text) {
        value = static_cast<char>(tolower(value));
    }
    return text;
}

bool validId(const string& text) {
    if (text.empty() || text.size() > 16 || !isalpha(text[0])) {
        return false;
    }
    for (char value : text) {
        if (!isalnum(value) && value != '_') {
            return false;
        }
    }
    return true;
}
}

namespace engine::lex {
vector<string> splitTokens(const string& raw) {
    istringstream stream(raw);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

LexLine parseLine(const string& raw) {
    vector<string> tokens = splitTokens(raw);
    if (tokens.empty()) {
        throw CliError{Status::Empty, "SYNTAX"};
    }
    LexLine line;
    line.command = upperCase(tokens[0]);
    if (line.command == "EXIT" || line.command == "QUIT") {
        return line;
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 ||
            token.find('=', equals + 1) != string::npos ||
            equals + 1 >= token.size()) {
            throw CliError{Status::BadArg, "SYNTAX"};
        }
        string key = lowerCase(token.substr(0, equals));
        string value = token.substr(equals + 1);
        if (line.fields.count(key) != 0) {
            throw CliError{Status::BadArg, "SYNTAX"};
        }
        line.fields[key] = value;
    }
    return line;
}

i64 parseInt(const string& text, i64 low, i64 high) {
    if (text.empty()) {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    size_t index = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (index == text.size()) {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    for (size_t cursor = index; cursor < text.size(); ++cursor) {
        if (!isdigit(static_cast<unsigned char>(text[cursor]))) {
            throw CliError{Status::BadArg, "BAD_ARG"};
        }
    }
    try {
        i64 value = stoll(text);
        if (value < low || value > high) {
            throw CliError{Status::BadArg, "BOUNDS"};
        }
        return value;
    } catch (const out_of_range&) {
        throw CliError{Status::BadArg, "BOUNDS"};
    }
}

string parseId(const string& text) {
    if (!validId(text)) {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    return text;
}

string parseToken(const string& text) {
    if (text.empty() || text.size() > 32 || !isalpha(text[0])) {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    for (char value : text) {
        if (!isalnum(value) && value != '_' && value != '-') {
            throw CliError{Status::BadArg, "BAD_ARG"};
        }
    }
    return text;
}

void requireFields(const Fields& fields, initializer_list<const char*> names) {
    for (const char* name : names) {
        if (fields.count(name) == 0) {
            throw CliError{Status::BadArg, "BAD_ARG"};
        }
    }
}

i64 optionalInt(const Fields& fields, const string& name,
                i64 fallback, i64 low, i64 high) {
    auto found = fields.find(name);
    if (found == fields.end()) {
        return fallback;
    }
    return parseInt(found->second, low, high);
}

string optionalToken(const Fields& fields, const string& name,
                     const string& fallback,
                     initializer_list<const char*> allowed) {
    auto found = fields.find(name);
    if (found == fields.end()) {
        return fallback;
    }
    string value = parseToken(found->second);
    for (const char* candidate : allowed) {
        if (value == candidate) {
            return value;
        }
    }
    throw CliError{Status::BadArg, "BAD_ARG"};
}
}
