#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr int MAX_ARGS = 12;
constexpr size_t MAX_VALUE = 96;

string trimText(const string &raw) {
    size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = raw.find_last_not_of(" \t\r\n");
    return raw.substr(first, last - first + 1);
}
} // namespace

ParsedLine engine::parseLine(const string &raw) {
    ParsedLine parsed;
    string text = trimText(raw);
    if (text.empty()) {
        return parsed;
    }
    istringstream stream(text);
    stream >> parsed.command;
    transform(parsed.command.begin(), parsed.command.end(), parsed.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    bool letters = true;
    for (char ch : parsed.command) {
        letters = letters && isalpha(static_cast<unsigned char>(ch)) != 0;
    }
    if (!letters) {
        throw EngineError("SYNTAX");
    }
    string token;
    int count = 0;
    while (stream >> token) {
        count += 1;
        if (count > MAX_ARGS) {
            throw EngineError("SYNTAX");
        }
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == token.size()) {
            throw EngineError("SYNTAX");
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (value.size() > MAX_VALUE) {
            throw EngineError("SYNTAX");
        }
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (parsed.args.count(key) != 0) {
            throw EngineError("SYNTAX");
        }
        parsed.args.emplace(key, value);
    }
    return parsed;
}

i64 engine::parseInteger(const string &text, i64 low, i64 high) {
    if (text.empty() || text.size() > 12) {
        throw EngineError("BAD_ARG");
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        throw EngineError("BAD_ARG");
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw EngineError("BAD_ARG");
        }
    }
    i64 value = stoll(text);
    if (value < low || value > high) {
        throw EngineError("BAD_ARG");
    }
    return value;
}

bool engine::hasArg(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

void engine::requireArgs(const Args &args, initializer_list<const char *> keys) {
    for (const char *key : keys) {
        if (args.find(string(key)) == args.end()) {
            throw EngineError("BAD_ARG");
        }
    }
}

void engine::rejectUnknown(const Args &args, const set<string> &allowed) {
    for (const auto &entry : args) {
        if (allowed.find(entry.first) == allowed.end()) {
            throw EngineError("UNKNOWN_ARG");
        }
    }
}
