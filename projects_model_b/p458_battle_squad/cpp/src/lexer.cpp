#include "common.hpp"

using namespace std;
using namespace engine;

string engine::status_tag(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN";
        case Status::Missing: return "MISSING";
        case Status::Value: return "VALUE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Full: return "FULL";
        case Status::History: return "HISTORY";
        default: return "OK";
    }
}

void engine::lex_fail(Status status) { throw ProtocolError(status); }

bool engine::Fields::has(const string& key) const {
    return values.find(key) != values.end();
}

vector<string> engine::lex_tokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Fields engine::lex_split_fields(const vector<string>& tokens, size_t start) {
    Fields fields;
    for (size_t i = start; i < tokens.size(); ++i) {
        const string& token = tokens[i];
        size_t mark = token.find('=');
        if (mark == string::npos || mark == 0 || mark + 1 == token.size()) {
            lex_fail(Status::Syntax);
        }
        string key = token.substr(0, mark);
        transform(key.begin(), key.end(), key.begin(), ::tolower);
        if (fields.has(key)) {
            lex_fail(Status::Duplicate);
        }
        fields.values[key] = token.substr(mark + 1);
    }
    return fields;
}

void engine::lex_require_keys(const Fields& fields, initializer_list<const char*> allowed) {
    for (const auto& entry : fields.values) {
        bool found = false;
        for (const char* key : allowed) {
            if (entry.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            lex_fail(Status::Unknown);
        }
    }
}

i64 engine::lex_int(const Fields& fields, const string& key, i64 low, i64 high) {
    if (!fields.has(key)) {
        lex_fail(Status::Missing);
    }
    const string& raw = fields.values.at(key);
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start == raw.size()) {
        lex_fail(Status::Value);
    }
    for (size_t i = start; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            lex_fail(Status::Value);
        }
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const exception&) {
        lex_fail(Status::Value);
    }
    if (value < low || value > high) {
        lex_fail(Status::Value);
    }
    return value;
}

optional<i64> engine::lex_optional_int(const Fields& fields, const string& key,
                                       i64 low, i64 high) {
    if (!fields.has(key)) {
        return nullopt;
    }
    return lex_int(fields, key, low, high);
}

string engine::lex_text(const Fields& fields, const string& key, size_t limit) {
    if (!fields.has(key)) {
        lex_fail(Status::Missing);
    }
    const string& value = fields.values.at(key);
    if (value.empty() || value.size() > limit) {
        lex_fail(Status::Value);
    }
    for (char ch : value) {
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) {
            lex_fail(Status::Value);
        }
    }
    return value;
}

string engine::lex_id(const Fields& fields) { return lex_text(fields, "id", 16); }

Role engine::lex_role(const Fields& fields) {
    if (!fields.has("role")) {
        lex_fail(Status::Missing);
    }
    return dom_role_from_text(fields.values.at("role"));
}

string engine::lex_upper(string text) {
    for (char& ch : text) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return text;
}
