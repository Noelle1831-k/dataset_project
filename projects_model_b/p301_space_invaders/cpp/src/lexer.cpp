#include "common.hpp"
using namespace std;
using namespace engine;

static bool has_key(const map<string, string>& args, const string& key) {
    return args.find(key) != args.end();
}

vector<string> engine::tokenize(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Request engine::decode_line(const string& line) {
    const vector<string> tokens = tokenize(line);
    if (tokens.empty()) throw ProtocolError("EMPTY");
    string command = tokens[0];
    for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) throw ProtocolError("SYNTAX");
        return Request{command, {}};
    }
    if (command != "INIT" && command != "SPAWN" && command != "MOVE" &&
        command != "FIRE" && command != "STEP" && command != "ROLLBACK" &&
        command != "REPORT") throw ProtocolError("CMD");
    map<string, string> args;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, split);
        if (has_key(args, key)) throw ProtocolError("SYNTAX");
        args[key] = token.substr(split + 1);
    }
    return Request{command, args};
}

i64 engine::parse_int_arg(const map<string, string>& args, const string& key,
                          i64 low, i64 high) {
    if (!has_key(args, key)) throw ProtocolError("ARG");
    const string text = args.at(key);
    size_t index = 0;
    if (text.empty()) throw ProtocolError("ARG");
    if (text[0] == '-') index = 1;
    if (index == text.size()) throw ProtocolError("ARG");
    for (size_t pos = index; pos < text.size(); ++pos) {
        if (!isdigit(static_cast<unsigned char>(text[pos]))) throw ProtocolError("ARG");
    }
    errno = 0;
    char* end = nullptr;
    const long long value = strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0') throw ProtocolError("ARG");
    if (value < low || value > high) throw ProtocolError("RANGE");
    return static_cast<i64>(value);
}

string engine::lower_text(string value) {
    for (char& ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return value;
}

string engine::parse_text_arg(const map<string, string>& args, const string& key,
                              initializer_list<string> allowed) {
    if (!has_key(args, key)) throw ProtocolError("ARG");
    string value = args.at(key);
    for (char& ch : value) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (const string& candidate : allowed) {
        if (candidate == value) return value;
    }
    throw ProtocolError("ARG");
}

void engine::ensure_keys(const map<string, string>& args, initializer_list<string> allowed) {
    for (const pair<const string, string>& entry : args) {
        bool found = false;
        for (const string& key : allowed) {
            if (entry.first == key) found = true;
        }
        if (!found) throw ProtocolError("SYNTAX");
    }
}
