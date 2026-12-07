#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool valid_id_char(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
}
}

bool engine::is_blank(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

i64 engine::decode_int(const string &text, i64 low, i64 high, const string &code) {
    if (text.empty()) {
        throw EngineError("ARG");
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        throw EngineError(code);
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw EngineError(code);
        }
    }
    if (text.size() - start > 1 && text[start] == '0') {
        throw EngineError(code);
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception &) {
        throw EngineError(code);
    }
    if (value < low || value > high) {
        throw EngineError("RANGE");
    }
    return value;
}

string engine::decode_id(const string &text) {
    if (text.empty() || text.size() > 20) {
        throw EngineError("ARG");
    }
    for (char ch : text) {
        if (!valid_id_char(ch)) {
            throw EngineError("ARG");
        }
    }
    return text;
}

string engine::decode_word(const string &text) {
    if (text.empty() || text.size() > 24) {
        throw EngineError("ARG");
    }
    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            throw EngineError("ARG");
        }
    }
    return text;
}

ParsedLine engine::parse_line(const string &line) {
    istringstream input(line);
    string command;
    input >> command;
    if (command.empty()) {
        throw EngineError("EMPTY");
    }
    transform(command.begin(), command.end(), command.begin(), [](unsigned char ch) {
        return static_cast<char>(toupper(ch));
    });
    for (char ch : command) {
        if (ch < 'A' || ch > 'Z') {
            throw EngineError("SYNTAX");
        }
    }
    map<string, string> fields;
    string piece;
    while (input >> piece) {
        size_t equals = piece.find('=');
        if (equals == string::npos || piece.find('=', equals + 1) != string::npos) {
            throw EngineError("SYNTAX");
        }
        string key = piece.substr(0, equals);
        string value = piece.substr(equals + 1);
        if (key.empty() || value.empty()) {
            throw EngineError("SYNTAX");
        }
        for (char ch : key) {
            if (ch < 'a' || ch > 'z') {
                throw EngineError("SYNTAX");
            }
        }
        if (fields.count(key) != 0) {
            throw EngineError("DUPLICATE");
        }
        fields[key] = value;
    }
    return ParsedLine{command, fields};
}
