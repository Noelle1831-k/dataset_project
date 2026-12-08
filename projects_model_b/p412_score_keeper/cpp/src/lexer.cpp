#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool ascii_letter(char value) {
    const unsigned code = static_cast<unsigned char>(value);
    return (code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z');
}

bool ascii_digit(char value) {
    const unsigned code = static_cast<unsigned char>(value);
    return code >= '0' && code <= '9';
}
}  // namespace

bool engine::is_team_token(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    if (!ascii_letter(text[0]) && !ascii_digit(text[0])) {
        return false;
    }
    for (size_t index = 1; index < text.size(); ++index) {
        const char value = text[index];
        if (!ascii_letter(value) && !ascii_digit(value) && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

bool engine::parse_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    string body = text;
    if (body[0] == '+' || body[0] == '-') {
        body = body.substr(1);
    }
    if (body.empty() || body.size() > 12) {
        return false;
    }
    for (char value : body) {
        if (!ascii_digit(value)) {
            return false;
        }
    }
    const i64 value = strtoll(text.c_str(), nullptr, 10);
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::has_shape(const Args &args, initializer_list<string> required) {
    if (args.size() != required.size()) {
        return false;
    }
    for (const string &key : required) {
        const auto found = args.find(key);
        if (found == args.end() || found->second.empty()) {
            return false;
        }
    }
    return true;
}

LexResult engine::lex_line(const string &line) {
    LexResult result;
    istringstream stream(line);
    vector<string> parts;
    string part;
    while (stream >> part) {
        parts.push_back(part);
    }
    if (parts.empty()) {
        return result;
    }
    string command = parts[0];
    for (char &value : command) {
        value = static_cast<char>(toupper(static_cast<unsigned char>(value)));
        if (!ascii_letter(value)) {
            result.error = "SYNTAX";
            return result;
        }
    }
    if (command.empty()) {
        result.error = "SYNTAX";
        return result;
    }
    result.command = command;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &token = parts[index];
        const auto equals = count(token.begin(), token.end(), '=');
        if (equals != 1) {
            result.error = "SYNTAX";
            return result;
        }
        const size_t split = token.find('=');
        string key = token.substr(0, split);
        const string value = token.substr(split + 1);
        for (char &letter : key) {
            letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));
        }
        string key_body = key;
        key_body.erase(remove(key_body.begin(), key_body.end(), '_'), key_body.end());
        if (key.empty() || key_body.empty() || value.empty()) {
            result.error = "SYNTAX";
            return result;
        }
        for (char letter : key_body) {
            if (!ascii_letter(letter)) {
                result.error = "SYNTAX";
                return result;
            }
        }
        if (result.args.find(key) != result.args.end()) {
            result.error = "SYNTAX";
            return result;
        }
        result.args[key] = value;
    }
    return result;
}
