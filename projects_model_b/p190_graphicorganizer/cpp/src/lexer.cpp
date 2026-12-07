#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Dup: return "DUP";
        case Status::Bounds: return "BOUNDS";
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN";
        default: return "OK";
    }
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
    if (text.empty()) throw EngineError{Status::BadArg};
    size_t pos = (text[0] == '-') ? 1 : 0;
    if (pos == text.size()) throw EngineError{Status::BadArg};
    for (size_t i = pos; i < text.size(); ++i)
        if (!isdigit(static_cast<unsigned char>(text[i]))) throw EngineError{Status::BadArg};
    try {
        i64 value = stoll(text);
        if (value < low || value > high) throw EngineError{Status::BadArg};
        return value;
    } catch (const out_of_range &) { throw EngineError{Status::BadArg}; }
}

string engine::decode_word(const string &text, const string &label) {
    if (text.empty() || text.size() > 24) throw EngineError{Status::BadArg};
    for (char ch : text)
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '.' && ch != '-')
            throw EngineError{Status::BadArg};
    if (label == "id" && text.size() > 16) throw EngineError{Status::BadArg};
    return text;
}

bool engine::parse_line(const string &line, string &command, Fields &fields) {
    istringstream input(line);
    vector<string> parts;
    string token;
    while (input >> token) parts.push_back(token);
    if (parts.empty()) return false;
    command = parts[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (command.empty()) throw EngineError{Status::Syntax};
    for (char ch : command)
        if (!isalpha(static_cast<unsigned char>(ch))) throw EngineError{Status::Syntax};
    fields.clear();
    for (size_t i = 1; i < parts.size(); ++i) {
        size_t eq = parts[i].find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == parts[i].size() ||
            parts[i].find('=', eq + 1) != string::npos) throw EngineError{Status::Syntax};
        string key = parts[i].substr(0, eq);
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (fields.count(key)) throw EngineError{Status::Syntax};
        fields[key] = parts[i].substr(eq + 1);
    }
    return true;
}

void engine::require_fields(const Fields &fields, Words allowed, Words required) {
    for (const auto &pair : fields) {
        bool known = false;
        for (const char *key : allowed) if (pair.first == key) known = true;
        if (!known) throw EngineError{Status::BadArg};
    }
    for (const char *key : required)
        if (!fields.count(key)) throw EngineError{Status::BadArg};
}
