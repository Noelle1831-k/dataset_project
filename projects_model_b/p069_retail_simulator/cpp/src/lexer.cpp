#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool is_sku_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
}

vector<string> split_tokens(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

}  // namespace

ParsedCommand engine::parse_command_line(const string& line) {
    const vector<string> tokens = split_tokens(line);
    ParsedCommand parsed;
    if (tokens.empty()) {
        return parsed;
    }
    parsed.command = tokens[0];
    transform(parsed.command.begin(), parsed.command.end(), parsed.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        if (tokens.size() != 1) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
        parsed.stop = true;
        return parsed;
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        const size_t at = token.find('=');
        if (at == string::npos) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
        string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (key.empty() || value.empty() || parsed.fields.count(key) != 0) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

i64 engine::decode_nonnegative(const string& text) {
    size_t index = 0;
    if (!text.empty() && text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw Fault(Status::BadArg, "ERR ARG");
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000000LL) {
            throw Fault(Status::BadArg, "ERR ARG");
        }
    }
    return value;
}

string engine::decode_sku(const string& text) {
    if (text.empty() || text.size() > 12) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    for (char ch : text) {
        if (!is_sku_char(ch)) {
            throw Fault(Status::BadArg, "ERR ARG");
        }
    }
    return text;
}

void engine::require_keys(const unordered_map<string, string>& fields,
                          const vector<string>& required) {
    for (const auto& entry : fields) {
        if (find(required.begin(), required.end(), entry.first) == required.end()) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
    }
    for (const string& key : required) {
        if (fields.count(key) == 0) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
    }
}

void engine::allow_only(const unordered_map<string, string>& fields,
                        const vector<string>& allowed) {
    for (const auto& entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
    }
}
