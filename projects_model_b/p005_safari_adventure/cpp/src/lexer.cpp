#include "common.hpp"

using namespace std;
using namespace engine;

static bool ascii_text(const string &word) {
    for (char ch : word) {
        if (static_cast<unsigned char>(ch) > 127) return false;
    }
    return true;
}

static string upper_copy(string word) {
    for (char &ch : word) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return word;
}

optional<ParsedLine> engine::parse_line(const string &raw) {
    istringstream input(raw);
    string token;
    vector<string> tokens;
    while (input >> token) tokens.push_back(token);
    if (tokens.empty()) return nullopt;
    ParsedLine line;
    line.command = upper_copy(tokens[0]);
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &part = tokens[index];
        size_t split = part.find('=');
        if (split != string::npos) {
            string key = part.substr(0, split);
            string value = part.substr(split + 1);
            for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
            if (key.empty() || value.empty() || !ascii_text(key) || line.args.count(key)) {
                throw CommandError("SYNTAX");
            }
            line.args[key] = value;
        } else {
            line.positionals.push_back(upper_copy(part));
        }
    }
    return line;
}

void engine::ensure_keys(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw CommandError("BAD_ARG");
        }
    }
}

string engine::token_arg(const Args &args, const string &key, bool required,
                         const string &fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw CommandError("BAD_ARG");
        return fallback;
    }
    if (found->second.empty()) throw CommandError("BAD_ARG");
    return upper_copy(found->second);
}

i64 engine::int_arg(const Args &args, const string &key, bool required, i64 fallback,
                    i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw CommandError("BAD_ARG");
        return fallback;
    }
    const string &raw = found->second;
    if (raw.empty()) throw CommandError("BAD_ARG");
    i64 value = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') throw CommandError("BAD_ARG");
        int digit = ch - '0';
        if (value > (numeric_limits<i64>::max() - digit) / 10) throw CommandError("BAD_ARG");
        value = value * 10 + digit;
    }
    if (value < low || value > high) throw CommandError("BAD_ARG");
    return value;
}
