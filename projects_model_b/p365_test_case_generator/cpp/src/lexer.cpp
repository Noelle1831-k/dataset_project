#include "common.hpp"
using namespace std;
using namespace engine;

static bool valid_key(const string &key) {
    if (key.empty() || key.size() > 12) return false;
    for (char ch : key) {
        if (!(islower(static_cast<unsigned char>(ch)) || ch == '_')) return false;
    }
    return true;
}

bool engine::lex_parse(const string &line, Parsed &out) {
    istringstream stream(line);
    string token;
    if (!(stream >> out.command)) return false;
    out.fields.clear();
    while (stream >> token) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || token.find('=', equals + 1) != string::npos) {
            throw Error{"SYNTAX"};
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (!valid_key(key) || value.empty() || out.fields.count(key) != 0) throw Error{"SYNTAX"};
        out.fields[key] = value;
    }
    return true;
}

i64 engine::lex_int(const string &raw, i64 low, i64 high) {
    if (raw.empty() || raw.size() > 12) fail(Status::BadArg);
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) fail(Status::BadArg);
    }
    i64 value = stoll(raw);
    if (value < low || value > high) fail(Status::BadArg);
    return value;
}

string engine::lex_id(const string &raw) {
    if (raw.empty() || raw.size() > 16) fail(Status::BadArg);
    for (char ch : raw) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) fail(Status::BadArg);
    }
    return raw;
}

bool engine::lex_has(const Fields &fields, const string &key) { return fields.count(key) != 0; }

string engine::lex_value(const Fields &fields, const string &key) {
    auto it = fields.find(key);
    if (it == fields.end()) throw Error{"SYNTAX"};
    return it->second;
}

void engine::lex_require_exact(const Fields &fields, initializer_list<string> required) {
    if (fields.size() != required.size()) throw Error{"SYNTAX"};
    for (const string &key : required) {
        if (fields.count(key) == 0) throw Error{"SYNTAX"};
    }
}

void engine::lex_require_subset(const Fields &fields, initializer_list<string> allowed) {
    for (const auto &entry : fields) {
        bool found = false;
        for (const string &key : allowed) found = found || key == entry.first;
        if (!found) throw Error{"SYNTAX"};
    }
}
