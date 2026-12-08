#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool valid_key(const string& key) {
    if (key.empty() || key[0] < 'a' || key[0] > 'z') return false;
    for (char ch : key) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) return false;
    }
    return true;
}

bool valid_id(const string& text) {
    if (text.empty() || text.size() > 16) return false;
    for (char ch : text) {
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) return false;
    }
    return true;
}
}  // namespace

vector<string> engine::tokenize(const string& line) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) tokens.push_back(token);
    return tokens;
}

ParsedLine engine::parse_line(const string& line) {
    const vector<string> tokens = tokenize(line);
    ParsedLine parsed;
    if (tokens.empty()) return parsed;
    parsed.command = tokens[0];
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        const size_t equals = token.find('=');
        if (equals == string::npos || equals != token.rfind('=')) throw EngineError(Status::Syntax);
        if (equals == 0 || equals + 1 == token.size()) throw EngineError(Status::Syntax);
        Field field{token.substr(0, equals), token.substr(equals + 1)};
        if (!valid_key(field.key) || has_key(parsed.fields, field.key)) throw EngineError(Status::Syntax);
        parsed.fields.push_back(field);
    }
    return parsed;
}

bool engine::has_key(const vector<Field>& fields, const string& key) {
    return find_value(fields, key) != nullptr;
}

const string* engine::find_value(const vector<Field>& fields, const string& key) {
    for (const Field& field : fields) {
        if (field.key == key) return &field.value;
    }
    return nullptr;
}

optional<i64> engine::optional_int(const vector<Field>& fields, const string& key,
                                   i64 low, i64 high) {
    const string* raw = find_value(fields, key);
    if (raw == nullptr) return nullopt;
    size_t start = 0;
    if (!raw->empty() && ((*raw)[0] == '+' || (*raw)[0] == '-')) start = 1;
    if (start == raw->size()) throw EngineError(Status::BadArg);
    for (size_t index = start; index < raw->size(); ++index) {
        if ((*raw)[index] < '0' || (*raw)[index] > '9') throw EngineError(Status::BadArg);
    }
    i64 value = 0;
    try {
        value = stoll(*raw);
    } catch (const exception&) {
        throw EngineError(Status::BadArg);
    }
    if (value < low || value > high) throw EngineError(Status::BadArg);
    return value;
}

i64 engine::int_field(const vector<Field>& fields, const string& key, i64 low, i64 high,
                      i64 fallback) {
    const optional<i64> value = optional_int(fields, key, low, high);
    return value.has_value() ? *value : fallback;
}

string engine::parse_id(const string& raw) {
    if (!valid_id(raw)) throw EngineError(Status::BadArg);
    return raw;
}

void engine::require_keys(const vector<Field>& fields, initializer_list<const char*> allowed) {
    for (const Field& field : fields) {
        bool found = false;
        for (const char* key : allowed) {
            if (field.key == key) { found = true; break; }
        }
        if (!found) throw EngineError(Status::Syntax);
    }
}
