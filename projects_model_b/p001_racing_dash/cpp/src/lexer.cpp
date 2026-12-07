#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool all_letters(const string &text)
{
    for (char ch : text) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return !text.empty();
}

bool valid_key(const string &text)
{
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!isalpha(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

}

ParsedLine engine::lex_decode(const string &line)
{
    ParsedLine parsed;
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        parsed.blank = true;
        return parsed;
    }
    parsed.command = token;
    for (char &ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (!all_letters(token)) {
        parsed.error = "BAD_SYNTAX";
        return parsed;
    }
    while (stream >> token) {
        size_t first = token.find('=');
        if (first == string::npos || first == 0 || first + 1 >= token.size() ||
            token.find('=', first + 1) != string::npos) {
            parsed.error = "BAD_SYNTAX";
            return parsed;
        }
        string key = token.substr(0, first);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (!valid_key(key)) {
            parsed.error = "BAD_SYNTAX";
            return parsed;
        }
        if (parsed.args.count(key) != 0) {
            parsed.error = "DUPLICATE_ARG";
            return parsed;
        }
        parsed.args[key] = token.substr(first + 1);
    }
    return parsed;
}

Status engine::lex_parse_int(const string &text, i64 low, i64 high,
                             i64 &value)
{
    if (text.empty()) {
        return Status::BadArg;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return Status::BadArg;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return Status::BadArg;
        }
    }
    try {
        i64 number = stoll(text);
        if (number < low || number > high) {
            return Status::BadArg;
        }
        value = number;
        return Status::Ok;
    } catch (...) {
        return Status::BadArg;
    }
}

string engine::lex_valid_id(const string &value, bool &ok)
{
    ok = false;
    if (value.empty() || value.size() > 12 ||
        !isalpha(static_cast<unsigned char>(value[0]))) {
        return "";
    }
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return "";
        }
    }
    ok = true;
    string canonical = value;
    for (char &ch : canonical) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return canonical;
}

string engine::lex_valid_name(const string &value, int low, int high, bool &ok)
{
    ok = false;
    if (static_cast<int>(value.size()) < low ||
        static_cast<int>(value.size()) > high) {
        return "";
    }
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return "";
        }
    }
    ok = true;
    return value;
}
