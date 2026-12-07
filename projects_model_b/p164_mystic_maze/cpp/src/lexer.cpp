#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool is_ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

}  // namespace

Status engine::lex_tokenize(const std::string& line, Command& command) {
    command.verb.clear();
    command.params.clear();
    if (line.size() > 4096) {
        return Status::Syntax;
    }
    vector<string> parts;
    string token;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!token.empty()) {
                parts.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return Status::Syntax;
    }
    for (char ch : parts[0]) {
        command.verb.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& part = parts[i];
        size_t split = part.find('=');
        if (split == string::npos || split == 0 || split + 1 == part.size()) {
            return Status::Syntax;
        }
        string key = part.substr(0, split);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        string raw = part.substr(split + 1);
        for (const auto& entry : command.params) {
            if (entry.first == key) {
                return Status::Syntax;
            }
        }
        command.params.push_back(make_pair(key, raw));
    }
    return Status::Ok;
}

const string* engine::lex_find(const Command& command, const string& key) {
    for (const auto& entry : command.params) {
        if (entry.first == key) {
            return &entry.second;
        }
    }
    return nullptr;
}

Status engine::lex_require(const Command& command, initializer_list<const char*> keys) {
    for (const char* key : keys) {
        if (lex_find(command, key) == nullptr) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

Status engine::lex_reject_extra(const Command& command, initializer_list<const char*> keys) {
    for (const auto& entry : command.params) {
        bool allowed = false;
        for (const char* key : keys) {
            if (entry.first == string(key)) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

Status engine::lex_parse_uint(const std::string& raw, i64 low, i64 high, i64& value) {
    if (raw.empty()) {
        return Status::BadArg;
    }
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
    }
    if (raw.size() > 9) {
        return Status::Range;
    }
    i64 total = 0;
    for (char ch : raw) {
        total = total * 10 + (ch - '0');
    }
    if (total < low || total > high) {
        return Status::Range;
    }
    value = total;
    return Status::Ok;
}

Status engine::lex_parse_id(const std::string& raw, std::string& value) {
    if (raw.empty() || raw.size() > 24) {
        return Status::BadArg;
    }
    for (char ch : raw) {
        if (ch == '_' || is_ascii_letter(ch) || (ch >= '0' && ch <= '9')) {
            continue;
        }
        return Status::BadArg;
    }
    value = raw;
    return Status::Ok;
}

bool engine::lex_known_verb(const std::string& verb) {
    static const char* kVerbs[] = {
        "REGISTER", "MOVE", "ENGAGE", "UPGRADE", "FILTER", "SCORE", "ROLLBACK", "EXIT", "QUIT",
    };
    for (const char* known : kVerbs) {
        if (verb == known) {
            return true;
        }
    }
    return false;
}
