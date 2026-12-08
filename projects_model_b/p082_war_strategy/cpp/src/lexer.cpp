#include "common.hpp"

using namespace std;

namespace engine {

void fail(Status status, const string &detail) {
    throw ProtocolError(status, detail);
}

string statusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::BadRange: return "BAD_RANGE";
        case Status::BadType: return "BAD_TYPE";
        case Status::BadSyntax: return "BAD_SYNTAX";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
        case Status::Internal: return "INTERNAL";
        case Status::Ok: break;
    }
    return "OK";
}

ParsedLine parseLine(const string &line) {
    ParsedLine parsed;
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        return parsed;
    }
    parsed.present = true;
    parsed.command = tokens[0];
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &part = tokens[index];
        size_t marker = part.find('=');
        if (marker == string::npos || marker == 0 || marker + 1 == part.size()
            || part.find('=', marker + 1) != string::npos) {
            fail(Status::BadSyntax, part);
        }
        string key = part.substr(0, marker);
        string value = part.substr(marker + 1);
        if (parsed.args.find(key) != parsed.args.end()) {
            fail(Status::BadArg, "duplicate " + key);
        }
        parsed.args[key] = value;
    }
    return parsed;
}

i64 decodeInt(const string &value, i64 low, i64 high) {
    size_t start = value.empty() ? 0 : (value[0] == '-' ? 1 : 0);
    if (start >= value.size()) {
        fail(Status::BadType, value);
    }
    for (size_t index = start; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) {
            fail(Status::BadType, value);
        }
    }
    i64 number = 0;
    try {
        number = stoll(value);
    } catch (const exception &) {
        fail(Status::BadRange, value);
    }
    if (number < low || number > high) {
        fail(Status::BadRange, value);
    }
    return number;
}

i64 optionalInt(const map<string, string> &args, const string &key,
                i64 fallback, i64 low, i64 high) {
    const auto it = args.find(key);
    if (it == args.end()) {
        return fallback;
    }
    return decodeInt(it->second, low, high);
}

i64 requiredInt(const map<string, string> &args, const string &key,
                i64 low, i64 high) {
    const auto it = args.find(key);
    if (it == args.end()) {
        fail(Status::BadArg, "missing " + key);
    }
    return decodeInt(it->second, low, high);
}

string textArg(const map<string, string> &args, const string &key,
               size_t limit) {
    const auto it = args.find(key);
    if (it == args.end()) {
        fail(Status::BadArg, "missing " + key);
    }
    const string &value = it->second;
    if (value.empty() || value.size() > limit) {
        fail(Status::BadArg, key);
    }
    for (char character : value) {
        if (!isalnum(static_cast<unsigned char>(character)) && character != '_') {
            fail(Status::BadArg, key);
        }
    }
    return value;
}

void allowOnly(const map<string, string> &args,
               const set<string> &allowed) {
    for (const auto &entry : args) {
        if (allowed.find(entry.first) == allowed.end()) {
            fail(Status::BadArg, "unknown " + entry.first);
        }
    }
}

}  // namespace engine
