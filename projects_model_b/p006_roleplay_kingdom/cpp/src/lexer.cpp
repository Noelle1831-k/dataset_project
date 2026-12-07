#include "common.hpp"
using namespace std;
using namespace engine;

Result engine::okResult(vector<string> lines) {
    return Result{Status::Ok, std::move(lines)};
}

Result engine::errResult(Status status) {
    return Result{status, {}};
}

string engine::statusError(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Syntax: return "SYNTAX";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Insufficient: return "INSUFFICIENT";
        case Status::Limit: return "LIMIT";
        case Status::RollbackRange: return "ROLLBACK_RANGE";
        default: return "SYNTAX";
    }
}

bool engine::lexValidAtom(const string& text, size_t limit) {
    if (text.empty() || text.size() > limit) return false;
    for (unsigned char ch : text) {
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

Status engine::lexParseUint(const string& text, i64& value) {
    if (text.empty()) return Status::Syntax;
    value = 0;
    for (unsigned char ch : text) {
        if (!isdigit(ch)) return Status::Syntax;
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) return Status::BadArg;
    }
    return Status::Ok;
}

Status engine::lexTokenize(const string& line, Command& command) {
    vector<string> parts;
    istringstream stream(line);
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) return Status::Empty;
    command.verb = parts[0];
    command.params.clear();
    if (command.verb.find('=') != string::npos || !lexValidAtom(command.verb, 16)) {
        return Status::Syntax;
    }
    for (unsigned char ch : command.verb) {
        if (islower(ch)) return Status::Syntax;
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& raw = parts[i];
        size_t eq = raw.find('=');
        if (eq == string::npos || eq == 0 || raw.find('=', eq + 1) != string::npos) {
            return Status::Syntax;
        }
        string key = raw.substr(0, eq);
        string value = raw.substr(eq + 1);
        if (!lexValidAtom(key, 16) || !lexValidAtom(value)) return Status::Syntax;
        if (command.params.count(key) != 0) return Status::Syntax;
        command.params[key] = value;
    }
    return Status::Ok;
}

Status engine::lexCheckKeys(const Command& command, const vector<string>& required,
                            const vector<string>& optional) {
    for (const string& key : required) {
        if (command.params.count(key) == 0) return Status::Syntax;
    }
    for (const auto& entry : command.params) {
        if (find(required.begin(), required.end(), entry.first) == required.end() &&
            find(optional.begin(), optional.end(), entry.first) == optional.end()) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}
