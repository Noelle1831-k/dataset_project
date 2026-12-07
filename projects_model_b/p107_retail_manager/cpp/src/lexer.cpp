#include "common.hpp"
#include <cctype>
#include <limits>

using namespace std;
using namespace engine;

namespace {
string trim(const string &input) {
    size_t first = 0;
    while (first < input.size() && isspace(static_cast<unsigned char>(input[first]))) ++first;
    size_t last = input.size();
    while (last > first && isspace(static_cast<unsigned char>(input[last - 1]))) --last;
    return input.substr(first, last - first);
}

string lowerWord(const string &input) {
    string result = input;
    for (char &ch : result) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return result;
}
}

Command engine::parseLine(const string &line) {
    istringstream stream(trim(line));
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) throw CliError("SYNTAX");
    Command command;
    command.name = lowerWord(parts[0]);
    for (char &ch : command.name) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t pos = parts[index].find('=');
        if (pos == string::npos) throw CliError("SYNTAX");
        string key = lowerWord(parts[index].substr(0, pos));
        string value = parts[index].substr(pos + 1);
        if (key.empty() || value.empty() || command.args.count(key)) throw CliError("ARG");
        command.args[key] = value;
    }
    return command;
}

i64 engine::decodeInt(const Args &args, const string &key, i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) throw CliError("ARG");
    const string &raw = found->second;
    size_t index = 0;
    bool negative = false;
    if (index < raw.size() && (raw[index] == '+' || raw[index] == '-')) {
        negative = raw[index] == '-';
        ++index;
    }
    if (index >= raw.size()) throw CliError("ARG");
    i64 value = 0;
    for (; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) throw CliError("ARG");
        if (value > 1000000000000LL) throw CliError("ARG");
        value = value * 10 + (raw[index] - '0');
    }
    if (negative) value = -value;
    if (value < low || value > high) throw CliError("ARG");
    return value;
}

i64 engine::decodeOptionalInt(const Args &args, const string &key, i64 fallback, i64 low, i64 high) {
    if (args.find(key) == args.end()) return fallback;
    return decodeInt(args, key, low, high);
}

void engine::validateKeys(const Args &args, const vector<string> &required, const vector<string> &optional) {
    for (const string &key : required) {
        if (args.find(key) == args.end()) throw CliError("ARG");
    }
    for (const auto &entry : args) {
        bool known = find(required.begin(), required.end(), entry.first) != required.end();
        known = known || find(optional.begin(), optional.end(), entry.first) != optional.end();
        if (!known) throw CliError("ARG");
    }
}

string engine::decodeChoice(const Args &args, const string &key, const vector<string> &choices,
                            const string &fallback) {
    string value = args.count(key) ? lowerWord(args.at(key)) : fallback;
    if (find(choices.begin(), choices.end(), value) == choices.end()) throw CliError("ARG");
    return value;
}
