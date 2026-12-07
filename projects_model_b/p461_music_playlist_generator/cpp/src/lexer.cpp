#include "common.hpp"
namespace engine {
using namespace std;

bool Command::has(const string& key) const {
    for (const auto& field : fields) {
        if (field.first == key) return true;
    }
    return false;
}

string Command::get(const string& key) const {
    for (const auto& field : fields) {
        if (field.first == key) return field.second;
    }
    return "";
}

bool lex_integer_text(const string& text) {
    size_t index = text.empty() ? 0 : (text[0] == '-' ? 1 : 0);
    if (index >= text.size()) return false;
    for (; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') return false;
    }
    return true;
}

bool lex_blank(const string& line) {
    for (char value : line) {
        if (value != ' ' && value != '\t' && value != '\r') return false;
    }
    return true;
}

Command lex_parse(const string& line) {
    Command command;
    stringstream stream(line);
    string piece;
    if (!(stream >> command.name)) return command;
    while (stream >> piece) {
        size_t split = piece.find('=');
        if (split == string::npos || split == 0 || split == piece.size() - 1) {
            throw EngineError("SYNTAX");
        }
        string key = piece.substr(0, split);
        string value = piece.substr(split + 1);
        if (command.has(key)) throw EngineError("SYNTAX");
        command.fields.emplace_back(key, value);
    }
    return command;
}

void lex_enforce(const Command& command, const vector<string>& allowed,
                 const vector<string>& required) {
    for (const auto& field : command.fields) {
        if (find(allowed.begin(), allowed.end(), field.first) == allowed.end()) {
            throw EngineError("SYNTAX");
        }
    }
    for (const auto& key : required) {
        if (!command.has(key)) throw EngineError("SYNTAX");
    }
}

i64 lex_int(const Command& command, const string& key, i64 low, i64 high,
            bool required, i64 fallback) {
    if (!command.has(key)) {
        if (required) throw EngineError("SYNTAX");
        return fallback;
    }
    string text = command.get(key);
    if (!lex_integer_text(text)) throw EngineError("SYNTAX");
    long long value = 0;
    try {
        value = stoll(text);
    } catch (const exception&) {
        throw EngineError("BAD_ARG");
    }
    if (value < low || value > high) throw EngineError("BAD_ARG");
    return value;
}

string lex_text(const Command& command, const string& key, bool required) {
    if (!command.has(key)) {
        if (required) throw EngineError("SYNTAX");
        return "";
    }
    string value = command.get(key);
    if (value.empty() || value.find('|') != string::npos || value.find('=') != string::npos) {
        throw EngineError("BAD_ARG");
    }
    return value;
}
}

