#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

namespace {

bool ascii_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool ascii_lower(char ch) {
    return ch >= 'a' && ch <= 'z';
}

bool ascii_upper(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

bool valid_value(const string& text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        if (!(ascii_alpha(ch) || ascii_digit(ch) || ch == '_' || ch == '-' ||
              ch == '/' || ch == '.')) {
            return false;
        }
    }
    return true;
}

bool has_key(const Command& command, const string& key) {
    for (const auto& item : command.args) {
        if (item.first == key) {
            return true;
        }
    }
    return false;
}

}  // namespace

namespace engine {

string status_name(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Exists: return "EXISTS";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Unknown: return "UNKNOWN";
    }
    return "UNKNOWN";
}

string error_line(Status status, const string& detail) {
    string text = "ERR " + status_name(status);
    if (!detail.empty()) {
        text += " " + detail;
    }
    return text;
}

Command tokenize_line(const string& line) {
    Command command;
    const auto first = line.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) {
        return command;
    }
    const auto last = line.find_last_not_of(" \t\r\n\f\v");
    istringstream stream(line.substr(first, last - first + 1));
    vector<string> words;
    string word;
    while (stream >> word) {
        words.push_back(word);
    }
    if (words.empty()) {
        return command;
    }
    if (words.size() > 9 || words[0].size() > 16) {
        command.status = Status::Syntax;
        return command;
    }
    for (char ch : words[0]) {
        if (!ascii_upper(ch)) {
            command.status = Status::Syntax;
            return command;
        }
    }
    command.name = words[0];
    for (size_t index = 1; index < words.size(); ++index) {
        const string& part = words[index];
        const auto eq = part.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == part.size()) {
            command.status = Status::Syntax;
            return command;
        }
        const string key = part.substr(0, eq);
        const string value = part.substr(eq + 1);
        if (key.size() > 16 || !valid_value(value)) {
            command.status = Status::Syntax;
            return command;
        }
        for (char ch : key) {
            if (!ascii_lower(ch)) {
                command.status = Status::Syntax;
                return command;
            }
        }
        if (has_key(command, key)) {
            command.status = Status::Syntax;
            return command;
        }
        command.args.emplace_back(key, value);
    }
    return command;
}

const string* argument(const Command& command, const string& key) {
    for (const auto& item : command.args) {
        if (item.first == key) {
            return &item.second;
        }
    }
    return nullptr;
}

bool accept_args(const Command& command, initializer_list<const char*> names,
                 string& detail) {
    for (const char* name : names) {
        if (!has_key(command, name)) {
            detail = name;
            return false;
        }
    }
    for (const auto& item : command.args) {
        bool found = false;
        for (const char* name : names) {
            if (item.first == name) {
                found = true;
                break;
            }
        }
        if (!found) {
            detail = item.first;
            return false;
        }
    }
    return true;
}

bool decode_int(const string& text, i64& value) {
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    size_t index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index == text.size()) {
        return false;
    }
    i64 result = 0;
    for (; index < text.size(); ++index) {
        const char ch = text[index];
        if (!ascii_digit(ch)) {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > 2147483647LL) {
            return false;
        }
    }
    value = sign * result;
    return true;
}

Status validate_team(const string& value) {
    return value.empty() || value.size() > 15 ? Status::BadArg : Status::Ok;
}

Status validate_league(const string& value) {
    return value.empty() || value.size() > 12 ? Status::BadArg : Status::Ok;
}

}  // namespace engine
