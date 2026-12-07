#include "common.hpp"

using namespace std;
using namespace engine;

bool Command::has(const string &key) const {
    return fields.find(key) != fields.end();
}

string Command::get(const string &key, const string &fallback) const {
    auto found = fields.find(key);
    return found == fields.end() ? fallback : found->second;
}

bool Command::only(initializer_list<const char *> allowed) const {
    for (const auto &item : fields) {
        bool accepted = false;
        for (const char *key : allowed) {
            if (item.first == key) {
                accepted = true;
                break;
            }
        }
        if (!accepted) {
            return false;
        }
    }
    return true;
}

bool Command::require(initializer_list<const char *> required) const {
    for (const char *key : required) {
        if (fields.find(key) == fields.end()) {
            return false;
        }
    }
    return true;
}

bool engine::is_blank(const string &line) {
    return line.find_first_not_of(" \t\r\n") == string::npos;
}

bool engine::parse_command(const string &line, Command &command) {
    istringstream stream(line);
    string name;
    if (!(stream >> name)) {
        return false;
    }
    command.name = upper_text(name);
    command.fields.clear();
    string token;
    while (stream >> token) {
        const size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == token.size()) {
            return false;
        }
        if (token.find('=', equals + 1) != string::npos) {
            return false;
        }
        const string key = lower_text(token.substr(0, equals));
        if (command.fields.find(key) != command.fields.end()) {
            return false;
        }
        command.fields[key] = token.substr(equals + 1);
    }
    return true;
}

bool engine::parse_integer(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == text.size() || text.size() - index > 9) {
        return false;
    }
    i64 parsed = 0;
    for (; index < text.size(); ++index) {
        const char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        parsed = parsed * 10 + (digit - '0');
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool engine::valid_identity(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (const char character : text) {
        const bool letter = (character >= 'A' && character <= 'Z') ||
                            (character >= 'a' && character <= 'z');
        const bool digit = character >= '0' && character <= '9';
        if (!letter && !digit && character != '_' && character != '-') {
            return false;
        }
    }
    return true;
}

string engine::upper_text(const string &text) {
    string result = text;
    for (char &character : result) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }
    }
    return result;
}

string engine::lower_text(const string &text) {
    string result = text;
    for (char &character : result) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character - 'A' + 'a');
        }
    }
    return result;
}

bool engine::choose(const string &text, initializer_list<const char *> choices,
                    string &chosen) {
    const string candidate = upper_text(text);
    for (const char *choice : choices) {
        if (candidate == choice) {
            chosen = candidate;
            return true;
        }
    }
    return false;
}
