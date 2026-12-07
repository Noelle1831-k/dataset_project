#include "common.hpp"
using namespace std;
using namespace engine;

EngineError::EngineError(Status code, const string &detail)
    : runtime_error(detail), status(code) {}

const char *engine::statusCode(Status status) {
    switch (status) {
    case Status::BadArg: return "E_ARG";
    case Status::NotFound: return "E_NOT_FOUND";
    case Status::Empty: return "E_EMPTY";
    case Status::Dup: return "E_DUP";
    case Status::Syntax: return "E_SYNTAX";
    case Status::Type: return "E_TYPE";
    default: return "E_INTERNAL";
    }
}

static bool validName(const string &value, size_t limit) {
    if (value.empty() || value.size() > limit) return false;
    for (char ch : value) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalnum(byte) && ch != '_' && ch != '-') return false;
    }
    return true;
}

static bool hasKey(const Fields &fields, const string &key) {
    return fields.find(key) != fields.end();
}

optional<ParsedLine> engine::tokenizeLine(const string &line) {
    istringstream stream(line);
    string command;
    if (!(stream >> command)) return nullopt;
    ParsedLine parsed;
    parsed.command = command;
    for (char &ch : parsed.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    string token;
    while (stream >> token) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split == token.size() - 1 ||
            token.find('=', split + 1) != string::npos) {
            throw EngineError(Status::Syntax, "field token");
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        for (char ch : key) {
            if (ch < 'a' || ch > 'z') throw EngineError(Status::Syntax, "field shape");
        }
        if (parsed.fields.find(key) != parsed.fields.end()) {
            throw EngineError(Status::BadArg, "duplicate field");
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

void engine::requireFields(const Fields &fields, initializer_list<const char *> required,
                           initializer_list<const char *> optional) {
    for (const auto &item : fields) {
        bool known = false;
        for (const char *key : required) known = known || item.first == key;
        for (const char *key : optional) known = known || item.first == key;
        if (!known) throw EngineError(Status::BadArg, "unknown field");
    }
    for (const char *key : required) {
        if (!hasKey(fields, key)) throw EngineError(Status::BadArg, "missing field");
    }
}

i64 engine::decodeInt(const Fields &fields, const string &key, i64 minimum, i64 maximum) {
    auto found = fields.find(key);
    if (found == fields.end()) throw EngineError(Status::BadArg, "missing integer");
    const string &raw = found->second;
    size_t start = (!raw.empty() && (raw[0] == '+' || raw[0] == '-')) ? 1 : 0;
    if (start >= raw.size()) throw EngineError(Status::Type, "integer");
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            throw EngineError(Status::Type, "integer");
        }
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const out_of_range &) {
        throw EngineError(Status::BadArg, "integer range");
    }
    if (value < minimum || value > maximum) throw EngineError(Status::BadArg, "integer range");
    return value;
}

i64 engine::decodeIntDefault(const Fields &fields, const string &key, i64 minimum,
                             i64 maximum, i64 fallback) {
    if (!hasKey(fields, key)) return fallback;
    return decodeInt(fields, key, minimum, maximum);
}

string engine::decodeId(const Fields &fields, const string &key) {
    auto found = fields.find(key);
    if (found == fields.end()) throw EngineError(Status::BadArg, "missing id");
    if (!validName(found->second, 24)) throw EngineError(Status::BadArg, "id syntax");
    return found->second;
}

string engine::decodeCategory(const Fields &fields, const string &key) {
    auto found = fields.find(key);
    if (found == fields.end()) throw EngineError(Status::BadArg, "missing category");
    if (!validName(found->second, 20)) throw EngineError(Status::BadArg, "category syntax");
    return found->second;
}

string engine::decodeEnum(const Fields &fields, const string &key,
                          initializer_list<const char *> choices) {
    auto found = fields.find(key);
    if (found == fields.end()) throw EngineError(Status::BadArg, "missing enum");
    string value = found->second;
    for (char &ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (const char *choice : choices) if (value == choice) return value;
    throw EngineError(Status::BadArg, "enum value");
}
