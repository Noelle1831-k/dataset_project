#include "common.hpp"

#include <cerrno>

using namespace std;
using namespace engine;

namespace {

const char *VERB_NAMES[] = {"INCOME", "EXPENSE", "GOAL", "FUND", "REPORT",
                            "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT"};

bool known_verb(const string &verb) {
    for (const char *name : VERB_NAMES) {
        if (verb == name) {
            return true;
        }
    }
    return false;
}

bool verb_shaped(const string &verb) {
    if (verb.empty() || verb.size() > 24) {
        return false;
    }
    if (verb[0] < 'A' || verb[0] > 'Z') {
        return false;
    }
    for (char ch : verb) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit) {
            return false;
        }
    }
    return true;
}

bool key_shaped(const string &key) {
    if (key.empty() || key.size() > 15) {
        return false;
    }
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (char ch : key) {
        bool lower = ch >= 'a' && ch <= 'z';
        if (!lower && ch != '_') {
            return false;
        }
    }
    return true;
}

vector<string> split_ws(const string &line) {
    vector<string> parts;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && (line[index] == ' ' || line[index] == '\t' ||
                                      line[index] == '\r' || line[index] == '\n')) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        if (index > start) {
            parts.push_back(line.substr(start, index - start));
        }
    }
    return parts;
}

}  // namespace

const char *engine::code_token(Code code) {
    switch (code) {
        case Code::Ok: return "OK";
        case Code::Syntax: return "SYNTAX";
        case Code::Type: return "TYPE";
        case Code::Range: return "RANGE";
        case Code::Unknown: return "UNKNOWN";
        case Code::Duplicate: return "DUP_ID";
        case Code::NotFound: return "NOT_FOUND";
        case Code::NoHistory: return "NO_HISTORY";
        case Code::Empty: return "EMPTY";
    }
    return "SYNTAX";
}

ParsedLine engine::parse_line(const string &line) {
    vector<string> parts = split_ws(line);
    if (parts.empty()) {
        throw ProtocolError(Code::Empty);
    }
    const string &verb = parts[0];
    if (!verb_shaped(verb)) {
        throw ProtocolError(Code::Syntax);
    }
    if (!known_verb(verb)) {
        throw ProtocolError(Code::Unknown);
    }
    if (parts.size() - 1 > MAX_FIELDS) {
        throw ProtocolError(Code::Syntax);
    }
    ParsedLine parsed;
    parsed.verb = verb;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &token = parts[index];
        size_t cut = token.find('=');
        if (cut == string::npos) {
            throw ProtocolError(Code::Syntax);
        }
        string key = token.substr(0, cut);
        string value = token.substr(cut + 1);
        if (!key_shaped(key)) {
            throw ProtocolError(Code::Syntax);
        }
        if (parsed.fields.find(key) != parsed.fields.end()) {
            throw ProtocolError(Code::Syntax);
        }
        if (value.empty()) {
            throw ProtocolError(Code::Syntax);
        }
        if (value.size() > MAX_VALUE_LEN) {
            throw ProtocolError(Code::Range);
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

i64 engine::parse_int(const string &text) {
    if (text.empty()) {
        throw ProtocolError(Code::Type);
    }
    size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        throw ProtocolError(Code::Type);
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            throw ProtocolError(Code::Type);
        }
    }
    errno = 0;
    char *end = nullptr;
    long long value = strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end != text.c_str() + text.size()) {
        throw ProtocolError(Code::Range);
    }
    return static_cast<i64>(value);
}

i64 engine::need_int(const Fields &fields, const string &key) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        throw ProtocolError(Code::Syntax);
    }
    return parse_int(it->second);
}

i64 engine::opt_int(const Fields &fields, const string &key, bool &present) {
    auto it = fields.find(key);
    present = it != fields.end();
    if (!present) {
        return 0;
    }
    return parse_int(it->second);
}

string engine::need_str(const Fields &fields, const string &key) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        throw ProtocolError(Code::Syntax);
    }
    if (it->second.size() > MAX_VALUE_LEN) {
        throw ProtocolError(Code::Range);
    }
    return it->second;
}

bool engine::opt_str(const Fields &fields, const string &key, string &out) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        return false;
    }
    if (it->second.size() > MAX_VALUE_LEN) {
        throw ProtocolError(Code::Range);
    }
    out = it->second;
    return true;
}

void engine::reject_extra(const Fields &fields, std::initializer_list<const char *> allowed) {
    for (const auto &entry : fields) {
        bool accepted = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                accepted = true;
                break;
            }
        }
        if (!accepted) {
            throw ProtocolError(Code::Syntax);
        }
    }
}
