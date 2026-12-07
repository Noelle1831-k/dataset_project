#include "common.hpp"

#include <cerrno>
#include <climits>
#include <set>

using namespace std;
using namespace engine;

namespace {

EngineError syntaxError() { return {Status::Syntax, "SYNTAX"}; }
EngineError argError() { return {Status::BadArg, "ARG"}; }

string lowerText(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

} // namespace

bool engine::validId(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

string engine::readId(const string &text) {
    if (!validId(text)) {
        throw EngineError{Status::BadArg, "ID"};
    }
    return text;
}

i64 engine::decodeInt(const string &text) {
    if (text.empty()) {
        throw argError();
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        throw argError();
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw argError();
        }
    }
    if (text.size() - start > 18) {
        throw argError();
    }
    try {
        return static_cast<i64>(stoll(text));
    } catch (const exception &) {
        throw argError();
    }
}

i64 engine::readBounded(const string &text, i64 low, i64 high) {
    i64 value = decodeInt(text);
    if (value < low || value > high) {
        throw argError();
    }
    return value;
}

bool engine::parseLine(const string &line, ParsedCommand &out) {
    const size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return false;
    }
    const size_t last = line.find_last_not_of(" \t\r\n");
    string text = line.substr(first, last - first + 1);
    istringstream stream(text);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty() || parts.size() > 5) {
        throw syntaxError();
    }
    out = ParsedCommand{};
    out.name = parts[0];
    for (char &ch : out.name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const size_t equal = parts[index].find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == parts[index].size()
            || parts[index].find('=', equal + 1) != string::npos) {
            throw syntaxError();
        }
        const string key = lowerText(parts[index].substr(0, equal));
        const string value = parts[index].substr(equal + 1);
        if (out.params.count(key) > 0) {
            throw syntaxError();
        }
        out.params[key] = value;
    }
    return true;
}

void engine::requireExact(const Params &params, const vector<string> &keys) {
    if (params.size() != keys.size()) {
        throw syntaxError();
    }
    for (const string &key : keys) {
        if (params.count(key) == 0) {
            throw syntaxError();
        }
    }
}

void engine::requireOptional(const Params &params, const vector<string> &required,
                             const vector<string> &optional) {
    set<string> allowed;
    for (const string &key : required) {
        allowed.insert(key);
    }
    for (const string &key : optional) {
        allowed.insert(key);
    }
    for (const auto &item : params) {
        if (allowed.count(item.first) == 0) {
            throw syntaxError();
        }
    }
    for (const string &key : required) {
        if (params.count(key) == 0) {
            throw syntaxError();
        }
    }
}

string engine::statusText(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Exists: return "EXISTS";
        case Status::BadSport: return "SPORT";
        default: return "UNKNOWN_CMD";
    }
}
