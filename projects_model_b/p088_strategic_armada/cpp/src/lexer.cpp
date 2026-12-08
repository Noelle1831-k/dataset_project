#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

void engine::split_command(const vector<string> &tokens, string &command, vector<string> &args) {
    if (tokens.empty()) { command = ""; args.clear(); return; }
    command = tokens[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    args.assign(tokens.begin() + 1, tokens.end());
}

string engine::parse_identifier(const string &text, const string &code) {
    if (text.empty() || text.size() > 12) throw EngineError(code);
    string lowered = text;
    for (char &ch : lowered) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (char ch : lowered) {
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) throw EngineError(code);
    }
    return lowered;
}

i64 engine::parse_int(const string &text, i64 low, i64 high, const string &code) {
    if (text.empty()) throw EngineError("TYPE");
    i64 value = 0;
    const char *begin = text.data();
    const char *end = begin + text.size();
    auto result = from_chars(begin, end, value);
    if (result.ec != errc() || result.ptr != end) throw EngineError("TYPE");
    if (value < low || value > high) throw EngineError(code);
    return value;
}

map<string, string> engine::parse_kv(const vector<string> &tokens, const set<string> &allowed) {
    map<string, string> result;
    for (const string &token : tokens) {
        auto at = token.find('=');
        if (at == string::npos) throw EngineError("SYNTAX");
        string key = token.substr(0, at);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        string value = token.substr(at + 1);
        if (value.empty() || allowed.count(key) == 0 || result.count(key) != 0) throw EngineError("SYNTAX");
        result[key] = value;
    }
    return result;
}

void engine::require_arity(const vector<string> &args, size_t count) {
    if (args.size() != count) throw EngineError("SYNTAX");
}
