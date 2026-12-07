#include "common.hpp"

using namespace std;

namespace engine {
namespace lex {

Command parse(const string &line) {
    istringstream stream(line);
    Command command;
    string token;
    if (!(stream >> command.verb)) throw EngineError("SYNTAX");
    for (char &ch : command.verb) ch = static_cast<char>(toupper(ch));
    for (char ch : command.verb) {
        if (!isalpha(static_cast<unsigned char>(ch))) throw EngineError("SYNTAX");
    }
    while (stream >> token) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            throw EngineError("SYNTAX");
        }
        string key = token.substr(0, at);
        for (char &ch : key) ch = static_cast<char>(tolower(ch));
        for (char ch : key) {
            if (!isalpha(static_cast<unsigned char>(ch))) throw EngineError("SYNTAX");
        }
        if (command.fields.count(key) != 0) throw EngineError("ARG");
        command.fields[key] = token.substr(at + 1);
    }
    return command;
}

i64 uintValue(const string &text, i64 maximum) {
    if (text.empty()) throw EngineError("ARG");
    for (char ch : text) {
        if (ch < '0' || ch > '9') throw EngineError("ARG");
    }
    i64 value = stoll(text);
    if (value < 0 || value > maximum) throw EngineError("ARG");
    return value;
}

string identifier(const string &text) {
    if (text.empty() || text.size() > 16) throw EngineError("ARG");
    for (char ch : text) {
        bool ok = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
        if (!ok) throw EngineError("ARG");
    }
    return text;
}

string requireField(const Command &command, const string &key) {
    auto found = command.fields.find(key);
    if (found == command.fields.end()) throw EngineError("ARG");
    return found->second;
}

bool hasField(const Command &command, const string &key) {
    return command.fields.count(key) != 0;
}

void rejectExtra(const Command &command, initializer_list<const char *> allowed) {
    for (const auto &item : command.fields) {
        bool ok = false;
        for (const char *key : allowed) {
            if (item.first == key) ok = true;
        }
        if (!ok) throw EngineError("ARG");
    }
}

}  // namespace lex
}  // namespace engine
