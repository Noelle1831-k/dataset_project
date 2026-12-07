#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const string kLangs[] = {"py", "js", "cpp", "c"};
const string kCodeChars =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789{}();=+-*/%<>!&|.,:_'\"[]#?";
}

Params engine::parse_line(const string& line, string& command) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) throw EngineError("SYNTAX");
    command = tokens.front();
    for (char& character : command) character = static_cast<char>(toupper(character));
    Params params;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const size_t separator = tokens[index].find('=');
        if (separator == string::npos || separator == 0 || separator + 1 == tokens[index].size()) {
            throw EngineError("SYNTAX");
        }
        string key = tokens[index].substr(0, separator);
        for (char& character : key) character = static_cast<char>(tolower(character));
        if (params.count(key) != 0) throw EngineError("SYNTAX");
        params[key] = tokens[index].substr(separator + 1);
    }
    return params;
}

void engine::require_keys(const Params& params, initializer_list<const char*> allowed,
                          initializer_list<const char*> required) {
    for (const auto& entry : params) {
        bool found = false;
        for (const char* name : allowed) {
            if (entry.first == name) found = true;
        }
        if (!found) throw EngineError("SYNTAX");
    }
    for (const char* name : required) {
        if (params.count(name) == 0) throw EngineError("SYNTAX");
    }
}

int engine::parse_integer(const string& value, int minimum, int maximum) {
    if (value.empty()) throw EngineError("ARG");
    for (char character : value) {
        if (!isdigit(static_cast<unsigned char>(character))) throw EngineError("ARG");
    }
    if (value.size() > 12) throw EngineError("RANGE");
    i64 number = 0;
    try {
        number = stoll(value);
    } catch (const exception&) {
        throw EngineError("RANGE");
    }
    if (number < minimum || number > maximum) throw EngineError("RANGE");
    return static_cast<int>(number);
}

string engine::parse_id(const string& value) {
    if (value.empty() || value.size() > static_cast<size_t>(kMaxId)) throw EngineError("ARG");
    for (char character : value) {
        if (!isalnum(static_cast<unsigned char>(character)) && character != '_' && character != '-') {
            throw EngineError("ARG");
        }
    }
    return value;
}

string engine::parse_lang(const string& value) {
    string lang = value;
    for (char& character : lang) character = static_cast<char>(tolower(character));
    for (const string& allowed : kLangs) {
        if (lang == allowed) return lang;
    }
    throw EngineError("ARG");
}

string engine::parse_code(const string& value) {
    if (value.empty() || value.size() > static_cast<size_t>(kMaxCode)) throw EngineError("ARG");
    for (char character : value) {
        if (kCodeChars.find(character) == string::npos) throw EngineError("ARG");
    }
    return value;
}

int engine::parse_steps(const string& value) {
    return parse_integer(value, 1, 8);
}
