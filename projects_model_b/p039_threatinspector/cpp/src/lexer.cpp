#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr size_t MAX_TOKENS = 14;
constexpr i64 MAX_NUMBER = 1000000;
}  // namespace

const char *engine::status_name(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "ARGS";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Range: return "RANGE";
        case Status::Capacity: return "CAPACITY";
        case Status::Invalid: return "INTERNAL";
    }
    return "INTERNAL";
}

string engine::upper_copy(const string &text) {
    string value = text;
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return value;
}

i64 engine::decode_int(const string &raw) {
    string body = raw;
    if (!body.empty() && body[0] == '-') body.erase(body.begin());
    if (body.empty() || body.size() > 8) throw EngineError("SYNTAX");
    for (char ch : body) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw EngineError("SYNTAX");
    }
    const i64 value = stoll(raw);
    if (llabs(value) > MAX_NUMBER) throw EngineError("SCORE");
    return value;
}

ParsedLine engine::parse_line(const string &line) {
    ParsedLine parsed;
    istringstream input(line);
    vector<string> parts;
    string token;
    while (input >> token) parts.push_back(token);
    if (parts.empty()) return parsed;
    if (parts.size() > MAX_TOKENS) throw EngineError("SYNTAX");
    parsed.blank = false;
    parsed.command = upper_copy(parts[0]);
    for (size_t i = 1; i < parts.size(); ++i) {
        const string &item = parts[i];
        const size_t split = item.find('=');
        if (split == string::npos || item.find('=', split + 1) != string::npos) {
            throw EngineError("SYNTAX");
        }
        const string key = upper_copy(item.substr(0, split));
        const string value = item.substr(split + 1);
        const string lower_key = [&key]() {
            string result = key;
            for (char &ch : result) {
                ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
            }
            return result;
        }();
        if (lower_key.empty() || value.empty() || parsed.args.count(lower_key) != 0) {
            throw EngineError("SYNTAX");
        }
        parsed.args[lower_key] = value;
    }
    return parsed;
}

void engine::require_keys(const map<string, string> &args,
                          const vector<string> &allowed,
                          const vector<string> &required) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw EngineError("SYNTAX");
        }
    }
    for (const string &key : required) {
        if (args.count(key) == 0) throw EngineError("ARGS");
    }
}

i64 engine::optional_int(const map<string, string> &args,
                         const string &key, i64 fallback) {
    const auto found = args.find(key);
    return found == args.end() ? fallback : decode_int(found->second);
}

void engine::enforce_arity(const string &command,
                           const map<string, string> &args) {
    if ((command == "REPORT" || command == "EXIT" || command == "QUIT")
            && !args.empty()) {
        throw EngineError("SYNTAX");
    }
}
