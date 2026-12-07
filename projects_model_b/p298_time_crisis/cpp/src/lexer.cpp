#include "common.hpp"

namespace engine {
using namespace std;

static string trim_copy(const string &line) {
    const auto first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const auto last = line.find_last_not_of(" \t\r\n");
    return line.substr(first, last - first + 1);
}

bool parse_line(const string &line, Command &out) {
    const string raw = trim_copy(line);
    if (raw.empty()) return false;
    istringstream stream(raw);
    string verb;
    stream >> verb;
    for (auto &letter : verb) letter = static_cast<char>(toupper(letter));
    out.verb = verb;
    out.args.clear();
    string item;
    while (stream >> item) {
        const auto equals = item.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == item.size()) {
            throw CliError("SYNTAX");
        }
        string key = item.substr(0, equals);
        const string value = item.substr(equals + 1);
        for (auto &letter : key) {
            if (letter < 'a' || letter > 'z') {
                if (letter != '_') throw CliError("SYNTAX");
            }
        }
        if (out.args.count(key)) throw CliError("SYNTAX");
        out.args.emplace(key, value);
    }
    return true;
}

void require_keys(const ArgMap &args, Names allowed, Names required) {
    for (const auto &entry : args) {
        bool known = false;
        for (const auto *name : allowed) {
            if (entry.first == name) known = true;
        }
        if (!known) throw CliError("SYNTAX");
    }
    for (const auto *name : required) {
        if (!args.count(name)) throw CliError("SYNTAX");
    }
}

i64 read_int(const ArgMap &args, const string &key, i64 low, i64 high) {
    const auto found = args.find(key);
    if (found == args.end()) throw CliError("SYNTAX");
    const string raw = found->second;
    if (raw.empty()) throw CliError("BAD_ARG");
    for (const char letter : raw) {
        if (!isdigit(static_cast<unsigned char>(letter))) throw CliError("BAD_ARG");
    }
    try {
        const i64 value = stoll(raw);
        if (value < low || value > high) throw CliError("BAD_ARG");
        return value;
    } catch (const out_of_range &) {
        throw CliError("BAD_ARG");
    }
}

optional<i64> read_opt_int(const ArgMap &args, const string &key, i64 low, i64 high) {
    if (!args.count(key)) return nullopt;
    return read_int(args, key, low, high);
}

string read_token(const ArgMap &args, const string &key, bool upper, bool lower) {
    const auto found = args.find(key);
    if (found == args.end()) throw CliError("SYNTAX");
    const string raw = found->second;
    if (raw.empty() || raw.size() > 24) throw CliError("BAD_ARG");
    for (const char letter : raw) {
        if (!isalnum(static_cast<unsigned char>(letter)) && letter != '_' && letter != '-') {
            throw CliError("BAD_ARG");
        }
    }
    string value = raw;
    if (upper) for (auto &letter : value) letter = static_cast<char>(toupper(letter));
    if (lower) for (auto &letter : value) letter = static_cast<char>(tolower(letter));
    return value;
}

optional<string> read_opt_token(const ArgMap &args, const string &key, bool lower) {
    if (!args.count(key)) return nullopt;
    return read_token(args, key, false, lower);
}

string read_choice(const ArgMap &args, const string &key, Names choices) {
    const string value = read_token(args, key, false, true);
    for (const auto *choice : choices) {
        if (value == choice) return value;
    }
    throw CliError("BAD_ARG");
}

optional<string> read_opt_choice(const ArgMap &args, const string &key, Names choices) {
    if (!args.count(key)) return nullopt;
    return read_choice(args, key, choices);
}
} // namespace engine
