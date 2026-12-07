#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool command_ok(const string &text) {
    if (text.empty() || !isalpha(static_cast<unsigned char>(text[0]))) return false;
    for (size_t i = 1; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!isupper(ch) && !isdigit(ch) && ch != '_') return false;
    }
    return true;
}

bool key_ok(const string &text) {
    if (text.empty() || !islower(static_cast<unsigned char>(text[0]))) return false;
    for (size_t i = 1; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!islower(ch) && !isdigit(ch) && ch != '_') return false;
    }
    return true;
}

string trimmed(const string &raw) {
    size_t first = 0;
    while (first < raw.size() && isspace(static_cast<unsigned char>(raw[first]))) ++first;
    size_t last = raw.size();
    while (last > first && isspace(static_cast<unsigned char>(raw[last - 1]))) --last;
    return raw.substr(first, last - first);
}
} // namespace

void engine::fail(const string &code, Status status) {
    throw ProtocolError{status, code};
}

bool engine::lex_line(const string &raw, string &command, Args &args, string &error) {
    error.clear();
    command.clear();
    args.clear();
    string line = trimmed(raw);
    if (line.empty()) return false;
    istringstream input(line);
    string token;
    input >> token;
    for (char &ch : token) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (!command_ok(token)) {
        error = "BAD_SYNTAX";
        return false;
    }
    command = token;
    while (input >> token) {
        size_t split = token.find('=');
        if (split == string::npos) {
            error = "BAD_SYNTAX";
            return false;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (!key_ok(key) || value.empty() || args.count(key) != 0) {
            error = "BAD_SYNTAX";
            return false;
        }
        args[key] = value;
    }
    return true;
}

void engine::ensure_keys(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            fail("BAD_ARG", Status::BadArg);
        }
    }
}

i64 engine::require_int(const Args &args, const string &key, i64 low, i64 high) {
    auto it = args.find(key);
    if (it == args.end()) fail("BAD_ARG", Status::BadArg);
    const string &raw = it->second;
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start >= raw.size()) fail("BAD_VALUE", Status::BadArg);
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) fail("BAD_VALUE", Status::BadArg);
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const exception &) {
        fail("BAD_VALUE", Status::BadArg);
    }
    if (value < low || value > high) fail("BAD_VALUE", Status::BadArg);
    return value;
}

optional<i64> engine::optional_int(const Args &args, const string &key, i64 low, i64 high) {
    if (args.find(key) == args.end()) return nullopt;
    return require_int(args, key, low, high);
}

optional<string> engine::optional_enum(const Args &args, const string &key,
                                       const vector<string> &choices) {
    auto it = args.find(key);
    if (it == args.end()) return nullopt;
    if (find(choices.begin(), choices.end(), it->second) == choices.end()) {
        fail("BAD_VALUE", Status::BadArg);
    }
    return it->second;
}
