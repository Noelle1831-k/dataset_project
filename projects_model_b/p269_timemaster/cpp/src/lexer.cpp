#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::decodeInt(const string &text) {
    if (text.empty()) throw Fault("ARG");
    int sign = 1;
    size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') sign = -1;
        index = 1;
    }
    if (index == text.size()) throw Fault("ARG");
    i64 value = 0;
    for (; index < text.size(); ++index) {
        unsigned char ch = static_cast<unsigned char>(text[index]);
        if (!std::isdigit(ch)) throw Fault("ARG");
        value = value * 10 + static_cast<i64>(ch - '0');
        if (value > 1000000000LL) throw Fault("ARG");
    }
    return static_cast<i64>(sign) * value;
}

Command engine::parseLine(const string &raw) {
    size_t first = raw.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) return Command{};
    size_t last = raw.find_last_not_of(" \t\r\n\f\v");
    string line = raw.substr(first, last - first + 1);
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.size() > 9) throw Fault("SYNTAX");
    Command command;
    command.verb = parts[0];
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t equals = parts[index].find('=');
        if (equals == string::npos) throw Fault("SYNTAX");
        if (equals == 0 || equals + 1 == parts[index].size()) throw Fault("ARG");
        string key = parts[index].substr(0, equals);
        if (command.args.count(key) != 0) throw Fault("ARG");
        command.args[key] = parts[index].substr(equals + 1);
    }
    return command;
}

bool engine::hasKey(const unordered_map<string, string> &args,
                    const string &key) {
    return args.find(key) != args.end();
}

string engine::getArg(const unordered_map<string, string> &args,
                      const string &key, const string &fallback) {
    auto found = args.find(key);
    return found == args.end() ? fallback : found->second;
}

void engine::requireKeys(const unordered_map<string, string> &args,
                         initializer_list<const char *> allowed,
                         initializer_list<const char *> required) {
    for (const auto &entry : args) {
        bool known = false;
        for (const char *key : allowed) {
            if (entry.first == key) known = true;
        }
        if (!known) throw Fault("ARG");
    }
    for (const char *key : required) {
        if (args.find(key) == args.end()) throw Fault("ARG");
    }
}
