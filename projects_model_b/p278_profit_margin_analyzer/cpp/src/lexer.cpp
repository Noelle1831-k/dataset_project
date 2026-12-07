#include "common.hpp"

using namespace std;
using namespace engine;

string engine::statusText(Status status) {
    switch (status) {
    case Status::BadArg: return "ERR ARG";
    case Status::NotFound: return "ERR NOT_FOUND";
    case Status::Empty: return "ERR EMPTY";
    case Status::Syntax: return "ERR SYNTAX";
    case Status::Type: return "ERR TYPE";
    case Status::Bounds: return "ERR BOUNDS";
    case Status::Duplicate: return "ERR DUPLICATE";
    case Status::Capacity: return "ERR CAPACITY";
    case Status::Rollback: return "ERR ROLLBACK";
    case Status::Unknown: return "ERR UNKNOWN";
    case Status::Ok: return "";
    }
    return "ERR UNKNOWN";
}

Status engine::fail(Status status, string &error) {
    error = statusText(status);
    return status;
}

static bool parseInteger(const string &raw, i64 &value) {
    if (raw.empty()) {
        return false;
    }
    size_t index = 0;
    const bool negative = raw[0] == '-';
    if (negative) {
        index = 1;
    }
    if (index >= raw.size() || raw.size() - index > 19) {
        return false;
    }
    i64 accumulated = 0;
    for (; index < raw.size(); ++index) {
        const char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        const i64 digit = ch - '0';
        if (accumulated > (numeric_limits<i64>::max() - digit) / 10) {
            return false;
        }
        accumulated = accumulated * 10 + digit;
    }
    value = negative ? -accumulated : accumulated;
    return true;
}

Status engine::lexEnsureKeys(const map<string, string> &params,
                             initializer_list<const char *> allowed, string &error) {
    for (const auto &item : params) {
        bool found = false;
        for (const char *name : allowed) {
            if (item.first == name) {
                found = true;
                break;
            }
        }
        if (!found) {
            return fail(Status::BadArg, error);
        }
    }
    return Status::Ok;
}

Status engine::lexReadInt(const map<string, string> &params, const string &key,
                          i64 fallback, bool required, i64 minimum, i64 maximum,
                          i64 &out, string &error) {
    const auto found = params.find(key);
    if (found == params.end()) {
        if (required) {
            return fail(Status::BadArg, error);
        }
        out = fallback;
        return Status::Ok;
    }
    i64 parsed = 0;
    if (!parseInteger(found->second, parsed)) {
        return fail(Status::Type, error);
    }
    if (parsed < minimum || parsed > maximum) {
        return fail(Status::Bounds, error);
    }
    out = parsed;
    return Status::Ok;
}

Status engine::lexReadChoice(const map<string, string> &params, const string &key,
                             initializer_list<const char *> allowed,
                             const string &fallback, string &out, string &error) {
    const auto found = params.find(key);
    if (found == params.end()) {
        out = fallback;
        return Status::Ok;
    }
    for (const char *name : allowed) {
        if (found->second == name) {
            out = name;
            return Status::Ok;
        }
    }
    return fail(Status::BadArg, error);
}

Status engine::lexParseLine(const string &line, ParsedLine &parsed, string &error) {
    parsed.command.clear();
    parsed.params.clear();
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return Status::Ok;
    }
    parsed.command = parts[0];
    transform(parsed.command.begin(), parsed.command.end(), parsed.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (parsed.command.find('=') != string::npos) {
        return fail(Status::Syntax, error);
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        token = parts[index];
        if (count(token.begin(), token.end(), '=') != 1) {
            return fail(Status::Syntax, error);
        }
        const size_t equalAt = token.find('=');
        string key = token.substr(0, equalAt);
        const string value = token.substr(equalAt + 1);
        if (key.empty() || value.empty()) {
            return fail(Status::Syntax, error);
        }
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        for (char ch : key) {
            const unsigned char byte = static_cast<unsigned char>(ch);
            if (!isalnum(byte) && ch != '_') {
                return fail(Status::Syntax, error);
            }
        }
        if (parsed.params.find(key) != parsed.params.end()) {
            return fail(Status::Syntax, error);
        }
        parsed.params[key] = value;
    }
    return Status::Ok;
}
