#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::parse_line(const string &text, ParsedLine &out) {
    size_t begin = 0;
    while (begin < text.size() && isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }
    size_t end = text.size();
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    string stripped = text.substr(begin, end - begin);
    if (stripped.empty() || stripped[0] == '#') {
        return false;
    }
    istringstream stream(stripped);
    string command;
    stream >> command;
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    out.command = command;
    out.args.clear();
    string token;
    while (stream >> token) {
        const size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) {
            throw InputError("SYNTAX");
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
        for (char c : key) {
            if (!isalnum(static_cast<unsigned char>(c)) && c != '_') {
                throw InputError("SYNTAX");
            }
        }
        if (out.args.count(key) != 0) {
            throw InputError("SYNTAX");
        }
        out.args.emplace(key, value);
    }
    return true;
}

void engine::require_exact(const map<string, string> &args,
                           initializer_list<const char *> required) {
    if (args.size() != required.size()) {
        throw InputError("SYNTAX");
    }
    for (const char *key : required) {
        if (args.count(key) == 0) {
            throw InputError("SYNTAX");
        }
    }
}

void engine::reject_args(const map<string, string> &args) {
    if (!args.empty()) {
        throw InputError("SYNTAX");
    }
}

i64 engine::parse_int_strict(const string &text, i64 low, i64 high) {
    if (text.empty() || text.size() > 12) {
        throw InputError("SYNTAX");
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        throw InputError("SYNTAX");
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            throw InputError("SYNTAX");
        }
    }
    errno = 0;
    char *end = nullptr;
    const i64 value = strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0' ||
        value < low || value > high) {
        throw InputError("BOUNDS");
    }
    return value;
}

i64 engine::int_arg(const map<string, string> &args, const string &key,
                    i64 low, i64 high) {
    const auto found = args.find(key);
    if (found == args.end()) {
        throw InputError("SYNTAX");
    }
    return parse_int_strict(found->second, low, high);
}

bool engine::valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char c : text) {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '-') {
            return false;
        }
    }
    return true;
}

string engine::id_arg(const map<string, string> &args, const string &key) {
    const auto found = args.find(key);
    if (found == args.end() || !valid_id(found->second)) {
        throw InputError("BOUNDS");
    }
    return found->second;
}
