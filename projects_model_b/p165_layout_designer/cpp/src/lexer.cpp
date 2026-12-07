#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool valid_command(const string &value) {
    if (value.size() < 2 || value.size() > 16) return false;
    if (!isupper(static_cast<unsigned char>(value[0]))) return false;
    for (char ch : value) {
        if (!isupper(static_cast<unsigned char>(ch)) && ch != '_') return false;
    }
    return true;
}

bool valid_key(const string &value) {
    if (value.empty() || value.size() > 16) return false;
    if (!islower(static_cast<unsigned char>(value[0]))) return false;
    for (char ch : value) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) &&
            ch != '_') {
            return false;
        }
    }
    return true;
}

} // namespace

namespace engine {

void fail(Status status) {
    throw Fault{status};
}

string status_code(Status status) {
    switch (status) {
    case Status::BadSyntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::IdExists: return "ID_EXISTS";
    case Status::Range: return "RANGE";
    default: return "SYNTAX";
    }
}

Lexed decode_line(const string &line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty() || !valid_command(parts[0])) fail(Status::BadSyntax);
    Lexed result;
    result.command = parts[0];
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        size_t eq = part.find('=');
        if (eq == string::npos) fail(Status::BadSyntax);
        string key = part.substr(0, eq);
        string value = part.substr(eq + 1);
        if (!valid_key(key) || value.empty() || result.fields.count(key) != 0) {
            fail(Status::BadSyntax);
        }
        result.fields[key] = value;
    }
    return result;
}

i64 parse_int(const string &value) {
    if (value.empty() || value.size() > 7) fail(Status::BadArg);
    size_t start = value[0] == '-' ? 1 : 0;
    if (start == value.size() || value.size() - start > 6) fail(Status::BadArg);
    for (size_t index = start; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) fail(Status::BadArg);
    }
    i64 number = 0;
    for (size_t index = start; index < value.size(); ++index) {
        number = number * 10 + (value[index] - '0');
    }
    if (start == 1) number = -number;
    if (number < -999999 || number > 999999) fail(Status::BadArg);
    return number;
}

string parse_id(const string &value) {
    if (value.empty() || value.size() > 32) fail(Status::BadArg);
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            fail(Status::BadArg);
        }
    }
    return value;
}

string parse_kind(const string &value) {
    if (value != "box" && value != "text" && value != "image") fail(Status::BadArg);
    return value;
}

Target parse_target(const string &value) {
    if (value == "all") return Target{"all", ""};
    size_t colon = value.find(':');
    if (colon == string::npos || colon == 0) fail(Status::BadArg);
    string prefix = value.substr(0, colon);
    string operand = value.substr(colon + 1);
    if (prefix == "kind") return Target{"kind", parse_kind(operand)};
    if (prefix == "id") return Target{"id", parse_id(operand)};
    fail(Status::BadArg);
}

void check_keys(const Fields &fields, const vector<string> &required,
                const vector<string> &optional) {
    for (const auto &entry : fields) {
        if (find(required.begin(), required.end(), entry.first) == required.end() &&
            find(optional.begin(), optional.end(), entry.first) == optional.end()) {
            fail(Status::BadArg);
        }
    }
    for (const string &key : required) {
        if (fields.count(key) == 0) fail(Status::BadArg);
    }
}

} // namespace engine
