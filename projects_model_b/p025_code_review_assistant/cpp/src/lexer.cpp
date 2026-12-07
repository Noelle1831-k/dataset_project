#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

bool lex_id(const string &value) {
    if (value.size() < 1 || value.size() > 16) return false;
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool lex_rule(const string &value) {
    if (value.size() < 2 || value.size() > 16) return false;
    for (char ch : value) {
        if (!isupper(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_') return false;
    }
    return true;
}

Args lex_parse(const string &line) {
    istringstream stream(line);
    string command;
    stream >> command;
    if (command.empty()) return Args{};
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (char ch : command) {
        if (!isalpha(static_cast<unsigned char>(ch))) throw EngineError("SYNTAX");
    }
    Args result;
    result.command = command;
    string token;
    while (stream >> token) {
        size_t at = token.find('=');
        if (at == string::npos) throw EngineError("SYNTAX");
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key.empty() || result.values.count(key)) throw EngineError("SYNTAX");
        result.values[key] = value;
    }
    return result;
}

i64 lex_int(const string &text, i64 low, i64 high) {
    if (text.empty()) throw EngineError("ARG");
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) throw EngineError("ARG");
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) throw EngineError("ARG");
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (...) {
        throw EngineError("ARG");
    }
    if (value < low || value > high) throw EngineError("RANGE");
    return value;
}

bool lex_has(const Args &args, const string &key) { return args.values.count(key) != 0; }

string lex_required(const Args &args, const string &key) {
    auto it = args.values.find(key);
    if (it == args.values.end()) throw EngineError("ARG");
    return it->second;
}

string lex_optional(const Args &args, const string &key, const string &fallback) {
    auto it = args.values.find(key);
    return it == args.values.end() ? fallback : it->second;
}

void lex_only(const Args &args, initializer_list<const char *> allowed) {
    for (const auto &item : args.values) {
        bool known = false;
        for (const char *key : allowed) if (item.first == key) known = true;
        if (!known) throw EngineError("ARG");
    }
}
} // namespace engine
